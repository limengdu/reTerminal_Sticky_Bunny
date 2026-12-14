# Habit Garden v1.1

Habit Garden is an offline daily habit tracker for Sticky Dachshund. Open it from launcher page two.

- **Today** shows which habits you have checked in today. Choose **Plant a habit** to enter a name, set **1–365 completed days** to bloom, and select a sunflower, rose, or tulip. There are four habit slots and names can use up to 20 characters from the on-screen keyboard.
- **Garden** shows each plant and this month's stem count. One check-in per habit per calendar day increases its progress. Missed days leave progress intact. Growth moves from seed to sprout and little plant where the target allows, reaches bloom at the chosen target, and reaches full growth at twice that target. Check-ins continue to add stems after full growth.
- **Bouquets** shows the last 24 months with check-ins, newest first. Each completed habit adds one stem of its selected plant to that month's bouquet. More check-ins increase the stem count, and checking in to habits with different plants adds variety. The screen shows exact stem counts and scales the bouquet drawing to fit.

The calendar comes from the device clock. When a new month is detected while the app is open or when returning to it, the previous month's check-ins become one saved bouquet. Months without check-ins produce no bouquet. An unavailable clock blocks check-ins. A date behind the current garden month or the selected habit's last check-in cannot add progress. The garden saves to its own versioned NVS record.

## Verification

Run `./tools/run_host_tests.sh` for the state, touch, and Canvas tests. The tests cover missed days, leap-day check-ins, duplicate taps, custom growth targets, month rollover, bouquet composition and retention, and touch controls in both orientations. Firmware deployment still needs physical acceptance for touch, e-paper refresh, and saved data across sleep and restart.
