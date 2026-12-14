
#include "mood_tracker_storage.h"

#include <algorithm>
#include <array>
#include <cstring>
#include <memory>
#include <new>

#include "nvs.h"

namespace {

// ======================================================
// STORAGE CONFIGURATION
// ======================================================

constexpr char kNamespace[] = "sticky_mood";
constexpr char kHistoryKey[] = "history_v1";

// Binary format identifier: FLMT
constexpr uint32_t kStorageMagic = 0x544D4C46U;

// Header:
// Magic number: 4 bytes
// Version:      4 bytes
// Record count: 4 bytes

constexpr size_t kHeaderSize = 12U;

// Serialized daily mood entry:
// Date:          4 bytes
// Mood:          1 byte
// Energy:        1 byte
// Mental clarity:1 byte
// Inner peace:   1 byte
// Sleep quality: 1 byte
// Flags:         1 byte
// Activities:    2 bytes

constexpr size_t kEntrySize = 12U;

// CRC32 checksum: 4 bytes
constexpr size_t kChecksumSize = 4U;

constexpr size_t kMaximumBlobSize =
    kHeaderSize +
    kMoodTrackerMaximumEntries * kEntrySize +
    kChecksumSize;

using StorageBuffer =
    std::array<uint8_t, kMaximumBlobSize>;

// ======================================================
// BINARY SERIALIZATION
// ======================================================

void write_u16(
    uint8_t *destination,
    uint16_t value)
{
    destination[0] =
        static_cast<uint8_t>(value & 0xFFU);

    destination[1] =
        static_cast<uint8_t>((value >> 8U) & 0xFFU);
}

void write_u32(
    uint8_t *destination,
    uint32_t value)
{
    destination[0] =
        static_cast<uint8_t>(value & 0xFFU);

    destination[1] =
        static_cast<uint8_t>((value >> 8U) & 0xFFU);

    destination[2] =
        static_cast<uint8_t>((value >> 16U) & 0xFFU);

    destination[3] =
        static_cast<uint8_t>((value >> 24U) & 0xFFU);
}

uint16_t read_u16(
    const uint8_t *source)
{
    return static_cast<uint16_t>(
        static_cast<uint16_t>(source[0]) |
        (static_cast<uint16_t>(source[1]) << 8U));
}

uint32_t read_u32(
    const uint8_t *source)
{
    return
        static_cast<uint32_t>(source[0]) |
        (static_cast<uint32_t>(source[1]) << 8U) |
        (static_cast<uint32_t>(source[2]) << 16U) |
        (static_cast<uint32_t>(source[3]) << 24U);
}

// ======================================================
// DATA INTEGRITY CHECKSUM
// ======================================================

uint32_t calculate_crc32(
    const uint8_t *data,
    size_t size)
{
    uint32_t crc = 0xFFFFFFFFU;

    for (size_t index = 0U;
         index < size;
         ++index) {

        crc ^= data[index];

        for (uint8_t bit = 0U;
             bit < 8U;
             ++bit) {

            if ((crc & 1U) != 0U) {

                crc =
                    (crc >> 1U) ^
                    0xEDB88320U;

            } else {

                crc >>= 1U;
            }
        }
    }

    return ~crc;
}

// ======================================================
// SERIALIZE ONE DAILY MOOD ENTRY
// ======================================================

void serialize_entry(
    uint8_t *destination,
    const MoodEntry &entry)
{
    write_u32(
        destination,
        entry.date_key);

    destination[4] =
        static_cast<uint8_t>(entry.mood);

    destination[5] =
        static_cast<uint8_t>(entry.energy);

    destination[6] =
        static_cast<uint8_t>(entry.mental_clarity);

    destination[7] =
        static_cast<uint8_t>(entry.inner_peace);

    destination[8] =
        static_cast<uint8_t>(entry.sleep_quality);

    destination[9] = entry.flags;

    write_u16(
        destination + 10U,
        entry.activity_tags);
}

// ======================================================
// DESERIALIZE ONE DAILY MOOD ENTRY
// ======================================================

MoodEntry deserialize_entry(
    const uint8_t *source)
{
    MoodEntry entry = {};

    entry.date_key =
        read_u32(source);

    entry.mood =
        static_cast<MoodLevel>(source[4]);

    entry.energy =
        static_cast<EnergyLevel>(source[5]);

    entry.mental_clarity =
        static_cast<MentalClarity>(source[6]);

    entry.inner_peace =
        static_cast<InnerPeace>(source[7]);

    entry.sleep_quality =
        static_cast<SleepQuality>(source[8]);

    entry.flags =
        source[9];

    entry.activity_tags =
        read_u16(source + 10U);

    return entry;
}

// ======================================================
// VALIDATE COMPLETE HISTORY
// ======================================================

bool history_is_valid(
    const MoodTrackerHistory &history)
{
    if (history.count >
        kMoodTrackerMaximumEntries) {

        return false;
    }

    uint32_t previous_date = 0U;

    for (size_t index = 0U;
         index < history.count;
         ++index) {

        const MoodEntry &entry =
            history.entries[index];

        if (!mood_tracker_entry_is_valid(entry)) {

            return false;
        }

        // Entries must be unique and
        // sorted in chronological order.

        if (previous_date != 0U &&
            entry.date_key <= previous_date) {

            return false;
        }

        previous_date = entry.date_key;
    }

    return true;
}

// ======================================================
// SERIALIZE COMPLETE HISTORY
// ======================================================

size_t serialize_history(
    const MoodTrackerHistory &history,
    StorageBuffer &buffer)
{
    buffer.fill(0U);

    write_u32(
        buffer.data(),
        kStorageMagic);

    write_u32(
        buffer.data() + 4U,
        kMoodTrackerStorageVersion);

    write_u32(
        buffer.data() + 8U,
        static_cast<uint32_t>(history.count));

    size_t offset = kHeaderSize;

    for (size_t index = 0U;
         index < history.count;
         ++index) {

        serialize_entry(
            buffer.data() + offset,
            history.entries[index]);

        offset += kEntrySize;
    }

    const uint32_t checksum =
        calculate_crc32(
            buffer.data(),
            offset);

    write_u32(
        buffer.data() + offset,
        checksum);

    return offset + kChecksumSize;
}

// ======================================================
// DESERIALIZE COMPLETE HISTORY
// ======================================================

esp_err_t deserialize_history(
    const uint8_t *data,
    size_t size,
    MoodTrackerHistory &history)
{
    if (data == nullptr ||
        size < kHeaderSize + kChecksumSize ||
        size > kMaximumBlobSize) {

        return ESP_ERR_INVALID_SIZE;
    }

    const uint32_t magic =
        read_u32(data);

    if (magic != kStorageMagic) {

        return ESP_ERR_INVALID_RESPONSE;
    }

    const uint32_t version =
        read_u32(data + 4U);

    if (version !=
        kMoodTrackerStorageVersion) {

        return ESP_ERR_NOT_SUPPORTED;
    }

    const uint32_t count =
        read_u32(data + 8U);

    if (count > kMoodTrackerMaximumEntries) {

        return ESP_ERR_INVALID_SIZE;
    }

    const size_t expected_size =
        kHeaderSize +
        static_cast<size_t>(count) * kEntrySize +
        kChecksumSize;

    if (size != expected_size) {

        return ESP_ERR_INVALID_SIZE;
    }

    // Verify data integrity before accepting
    // any stored record.

    const uint32_t stored_checksum =
        read_u32(
            data + size - kChecksumSize);

    const uint32_t calculated_checksum =
        calculate_crc32(
            data,
            size - kChecksumSize);

    if (stored_checksum !=
        calculated_checksum) {

        return ESP_ERR_INVALID_CRC;
    }

    // Allocate on heap to avoid placing a
    // large history object on the task stack.

    std::unique_ptr<MoodTrackerHistory>
        loaded_history(
            new (std::nothrow)
                MoodTrackerHistory{});

    if (!loaded_history) {

        return ESP_ERR_NO_MEM;
    }

    loaded_history->count = count;

    size_t offset = kHeaderSize;

    for (size_t index = 0U;
         index < count;
         ++index) {

        loaded_history->entries[index] =
            deserialize_entry(
                data + offset);

        offset += kEntrySize;
    }

    if (!history_is_valid(*loaded_history)) {

        return ESP_ERR_INVALID_RESPONSE;
    }

    history = *loaded_history;

    return ESP_OK;
}

// ======================================================
// FIND INSERTION POSITION
// ======================================================

size_t find_insert_position(
    const MoodTrackerHistory &history,
    uint32_t date_key)
{
    size_t left = 0U;
    size_t right = history.count;

    while (left < right) {

        const size_t middle =
            left + (right - left) / 2U;

        if (history.entries[middle].date_key <
            date_key) {

            left = middle + 1U;

        } else {

            right = middle;
        }
    }

    return left;
}

}  // namespace

// ======================================================
// LOAD PERSISTENT MOOD HISTORY
// ======================================================

esp_err_t mood_tracker_storage_load(
    MoodTrackerHistory &history)
{
    nvs_handle_t handle = 0;

    esp_err_t result =
        nvs_open(
            kNamespace,
            NVS_READONLY,
            &handle);

    // First launch:
    // The mood storage namespace does not exist yet.

    if (result == ESP_ERR_NVS_NOT_FOUND) {

        history.count = 0U;

        return ESP_OK;
    }

    if (result != ESP_OK) {

        return result;
    }

    size_t blob_size = 0U;

    result =
        nvs_get_blob(
            handle,
            kHistoryKey,
            nullptr,
            &blob_size);

    if (result == ESP_ERR_NVS_NOT_FOUND) {

        nvs_close(handle);

        history.count = 0U;

        return ESP_OK;
    }

    if (result != ESP_OK) {

        nvs_close(handle);

        return result;
    }

    if (blob_size <
            kHeaderSize + kChecksumSize ||
        blob_size > kMaximumBlobSize) {

        nvs_close(handle);

        return ESP_ERR_INVALID_SIZE;
    }

    std::unique_ptr<StorageBuffer>
        buffer(
            new (std::nothrow)
                StorageBuffer{});

    if (!buffer) {

        nvs_close(handle);

        return ESP_ERR_NO_MEM;
    }

    result =
        nvs_get_blob(
            handle,
            kHistoryKey,
            buffer->data(),
            &blob_size);

    nvs_close(handle);

    if (result != ESP_OK) {

        return result;
    }

    return deserialize_history(
        buffer->data(),
        blob_size,
        history);
}

// ======================================================
// SAVE PERSISTENT MOOD HISTORY
// ======================================================

esp_err_t mood_tracker_storage_save(
    const MoodTrackerHistory &history)
{
    if (!history_is_valid(history)) {

        return ESP_ERR_INVALID_ARG;
    }

    std::unique_ptr<StorageBuffer>
        buffer(
            new (std::nothrow)
                StorageBuffer{});

    if (!buffer) {

        return ESP_ERR_NO_MEM;
    }

    const size_t blob_size =
        serialize_history(
            history,
            *buffer);

    nvs_handle_t handle = 0;

    esp_err_t result =
        nvs_open(
            kNamespace,
            NVS_READWRITE,
            &handle);

    if (result != ESP_OK) {

        return result;
    }

    result =
        nvs_set_blob(
            handle,
            kHistoryKey,
            buffer->data(),
            blob_size);

    if (result == ESP_OK) {

        result = nvs_commit(handle);
    }

    nvs_close(handle);

    return result;
}

// ======================================================
// INSERT OR UPDATE DAILY RECORD
// ======================================================

esp_err_t mood_tracker_storage_upsert(
    MoodTrackerHistory &history,
    const MoodEntry &entry)
{
    if (!mood_tracker_entry_is_valid(entry) ||
        !history_is_valid(history)) {

        return ESP_ERR_INVALID_ARG;
    }

    const size_t position =
        find_insert_position(
            history,
            entry.date_key);

    const bool already_exists =
        position < history.count &&
        history.entries[position].date_key ==
            entry.date_key;

    // Existing entries can still be edited
    // when the history is full.

    if (!already_exists &&
        history.count >=
            kMoodTrackerMaximumEntries) {

        return ESP_ERR_NVS_NOT_ENOUGH_SPACE;
    }

    // Work on a copy so RAM history is not changed
    // if the persistent save fails.

    std::unique_ptr<MoodTrackerHistory>
        updated(
            new (std::nothrow)
                MoodTrackerHistory(history));

    if (!updated) {

        return ESP_ERR_NO_MEM;
    }

    if (already_exists) {

        updated->entries[position] = entry;

    } else {

        for (size_t index = updated->count;
             index > position;
             --index) {

            updated->entries[index] =
                updated->entries[index - 1U];
        }

        updated->entries[position] = entry;

        ++updated->count;
    }

    const esp_err_t result =
        mood_tracker_storage_save(*updated);

    if (result != ESP_OK) {

        return result;
    }

    history = *updated;

    return ESP_OK;
}

// ======================================================
// FIND A DAILY MOOD ENTRY
// ======================================================

const MoodEntry *mood_tracker_storage_find(
    const MoodTrackerHistory &history,
    uint32_t date_key)
{
    if (!mood_tracker_is_valid_date(date_key) ||
        history.count >
            kMoodTrackerMaximumEntries) {

        return nullptr;
    }

    const size_t position =
        find_insert_position(
            history,
            date_key);

    if (position < history.count &&
        history.entries[position].date_key ==
            date_key &&
        mood_tracker_entry_is_valid(
            history.entries[position])) {

        return &history.entries[position];
    }

    return nullptr;
}

// ======================================================
// DELETE ONE DAILY MOOD ENTRY
// ======================================================

esp_err_t mood_tracker_storage_delete(
    MoodTrackerHistory &history,
    uint32_t date_key)
{
    if (!mood_tracker_is_valid_date(date_key) ||
        !history_is_valid(history)) {

        return ESP_ERR_INVALID_ARG;
    }

    const size_t position =
        find_insert_position(
            history,
            date_key);

    if (position >= history.count ||
        history.entries[position].date_key !=
            date_key) {

        return ESP_ERR_NOT_FOUND;
    }

    std::unique_ptr<MoodTrackerHistory>
        updated(
            new (std::nothrow)
                MoodTrackerHistory(history));

    if (!updated) {

        return ESP_ERR_NO_MEM;
    }

    for (size_t index = position;
         index + 1U < updated->count;
         ++index) {

        updated->entries[index] =
            updated->entries[index + 1U];
    }

    --updated->count;

    updated->entries[updated->count] = {};

    const esp_err_t result =
        mood_tracker_storage_save(*updated);

    if (result != ESP_OK) {

        return result;
    }

    history = *updated;

    return ESP_OK;
}

// ======================================================
// CLEAR ALL MOOD TRACKER HISTORY
// ======================================================

esp_err_t mood_tracker_storage_clear(
    MoodTrackerHistory &history)
{
    nvs_handle_t handle = 0;

    esp_err_t result =
        nvs_open(
            kNamespace,
            NVS_READWRITE,
            &handle);

    if (result != ESP_OK) {

        return result;
    }

    // Only delete the Mood Tracker history.
    // Never erase the entire NVS partition.

    result =
        nvs_erase_key(
            handle,
            kHistoryKey);

    if (result == ESP_ERR_NVS_NOT_FOUND) {

        result = ESP_OK;
    }

    if (result == ESP_OK) {

        result = nvs_commit(handle);
    }

    nvs_close(handle);

    if (result != ESP_OK) {

        return result;
    }

    for (size_t index = 0U;
         index < kMoodTrackerMaximumEntries;
         ++index) {

        history.entries[index] = {};
    }

    history.count = 0U;

    return ESP_OK;
}

// ======================================================
// HISTORY SIZE
// ======================================================

size_t mood_tracker_storage_count(
    const MoodTrackerHistory &history)
{
    return history.count;
}

// ======================================================
// STORAGE CAPACITY
// ======================================================

bool mood_tracker_storage_is_full(
    const MoodTrackerHistory &history)
{
    return history.count >=
           kMoodTrackerMaximumEntries;
}

// ======================================================
// CALCULATE STATISTICS FROM STORED HISTORY
// ======================================================

MoodStatistics mood_tracker_storage_statistics(
    const MoodTrackerHistory &history,
    uint32_t today,
    MoodTrackerPeriod period)
{
    if (history.count >
        kMoodTrackerMaximumEntries) {

        return {};
    }

    return mood_tracker_calculate_statistics(
        history.entries,
        history.count,
        today,
        period);
}
