
#include "desktop_pet_state.h"

#include <algorithm>
#include <cctype>
#include <cstring>

#include "desktop_pet_daily.h"
#include "pet_dialogue.h"

namespace {

const PetCoreProfile &active_profile()
{
#if STICKY_DESKTOP_PET_TEST_MODE
    return pet_core_test_profile();
#else
    return pet_core_production_profile();
#endif
}

uint32_t active_care_day_key(const DesktopPetState &state)
{
#if STICKY_DESKTOP_PET_TEST_MODE
    return 0x80000000U | static_cast<uint32_t>(state.pet.day);
#else
    return state.pet.current_day_key;
#endif
}

PetCoreAction core_action(DesktopPetAction action)
{
    switch (action) {
    case DesktopPetAction::Feed:
        return PetCoreAction::Feed;
    case DesktopPetAction::Pet:
        return PetCoreAction::Pet;
    case DesktopPetAction::Play:
        return PetCoreAction::Play;
    default:
        return PetCoreAction::Pet;
    }
}

DesktopPetPose action_pose(DesktopPetAction action)
{
    switch (action) {
    case DesktopPetAction::Feed:
        return DesktopPetPose::Feed;
    case DesktopPetAction::Pet:
        return DesktopPetPose::Pet;
    case DesktopPetAction::Play:
        return DesktopPetPose::Play;
    default:
        return DesktopPetPose::Idle;
    }
}

DesktopPetPerformance action_performance(DesktopPetAction action)
{
    switch (action) {
    case DesktopPetAction::Feed:
        return DesktopPetPerformance::Eating;
    case DesktopPetAction::Pet:
        return DesktopPetPerformance::ReceivingPet;
    case DesktopPetAction::Play:
        return DesktopPetPerformance::Playing;
    default:
        return DesktopPetPerformance::None;
    }
}

// ======================================================
// FLORZINHA - Rewarded interactions
// ======================================================

const char *rewarded_message(DesktopPetAction action)
{
    switch (action) {
    case DesktopPetAction::Feed:
        return "UAGU! THAT WAS DELICIOUS!";
    case DesktopPetAction::Pet:
        return "OH BUDUUU! SO MELEM!";
    case DesktopPetAction::Play:
        return "UAAA! LET'S PLAY!";
    default:
        return "LET'S SPEND TODAY TOGETHER.";
    }
}

const char *companion_message(DesktopPetAction action)
{
    switch (action) {
    case DesktopPetAction::Feed:
        return "I'M FULL. THANK YOU, BUFU!";
    case DesktopPetAction::Pet:
        return "I LOVE YOUR GENTLE PATS.";
    case DesktopPetAction::Play:
        return "ONE MORE LITTLE ADVENTURE!";
    default:
        return "LET'S HAVE A MELEM MOMENT.";
    }
}

// ======================================================
// FLORZINHA - Personality-specific care messages
// ======================================================

const char *personality_care_message(const DesktopPetState &state,
                                     DesktopPetAction action)
{
    if (state.pet.stage != PetLifeStage::Youth &&
        state.pet.stage != PetLifeStage::Adult) {
        return nullptr;
    }

    const bool adult = state.pet.stage == PetLifeStage::Adult;

    switch (state.pet.branch) {

    // Gourmet personality

    case PetPersonalityBranch::Foodie:
        if (action == DesktopPetAction::Feed) {
            return adult ? "A GOURMET ALWAYS EATS WELL!"
                         : "MELEM MELEM! MY FAVORITE!";
        }

        if (action == DesktopPetAction::Pet) {
            return adult ? "CUDDLES AFTER DINNER. PERFECT."
                         : "PATS MAKE SNACKS BETTER!";
        }

        return adult ? "LET'S WALK OFF THAT SNACK!"
                     : "RACE YOU TO THE KITCHEN!";

    // Sweetheart personality

    case PetPersonalityBranch::Affectionate:
        if (action == DesktopPetAction::Feed) {
            return adult ? "EVERY MEAL IS WARMER WITH YOU."
                         : "SHARING MAKES IT TASTIER!";
        }

        if (action == DesktopPetAction::Pet) {
            return adult ? "YOU ARE THE BULU TO MY BUFU."
                         : "OH BUDUUU! MORE CUDDLES!";
        }

        return adult ? "OUR PLAYTIME IS MY FAVORITE."
                     : "UAGU! I LOVE PLAYING WITH YOU!";

    // Explorer personality

    case PetPersonalityBranch::Active:
        if (action == DesktopPetAction::Feed) {
            return adult ? "TRAIL FUEL, THEN WE EXPLORE!"
                         : "LITTLE PAWS NEED BIG ENERGY!";
        }

        if (action == DesktopPetAction::Pet) {
            return adult ? "EVEN EXPLORERS NEED CUDDLES."
                         : "A QUICK PAT, THEN WE RUN!";
        }

        return adult ? "THE NEXT TRAIL IS OURS!"
                     : "CATCH ME, LITTLE XUBULU!";

    case PetPersonalityBranch::Undecided:
    default:
        return nullptr;
    }
}

const char *stage_care_message(DesktopPetState &state,
                               DesktopPetAction action)
{
    const char *personality_message =
        personality_care_message(state, action);

    if (personality_message != nullptr) {
        return personality_message;
    }

    if (state.pet.stage != PetLifeStage::Child) {
        return nullptr;
    }

    PetDialogueContext context = PetDialogueContext::Pet;

    switch (action) {
    case DesktopPetAction::Feed:
        context = PetDialogueContext::Feed;
        break;

    case DesktopPetAction::Play:
        context = PetDialogueContext::Play;
        break;

    case DesktopPetAction::Pet:
    default:
        break;
    }

    const uint32_t random_value =
        static_cast<uint32_t>(state.pet.day) * 2654435761U +
        static_cast<uint32_t>(state.pet.growth) * 97U +
        static_cast<uint32_t>(action);

    const PetDialogueEntry *entry =
        pet_dialogue_pick(state.pet, context, random_value);

    return entry == nullptr ? nullptr : entry->text;
}

DesktopPetActionResult apply_care(DesktopPetState &state,
                                  DesktopPetAction action)
{
    const uint16_t previous_streak = state.pet.care_streak;
    const uint16_t previous_best_streak = state.pet.best_care_streak;

    const PetCoreActionResult core_result =
        pet_core_apply_action_for_day(
            state.pet,
            core_action(action),
            active_profile(),
            active_care_day_key(state));

    state.pet.activity = PetActivity::Idle;

    DesktopPetActionResult result = {};

    result.changed = core_result.changed;

    result.rewarded =
        core_result.growth_delta > 0 ||
        core_result.bond_delta > 0;

    result.growth_delta = static_cast<uint16_t>(
        std::max<int16_t>(core_result.growth_delta, 0));

    result.love_delta = static_cast<uint8_t>(
        std::max<int8_t>(core_result.bond_delta, 0));

    result.pose = action_pose(action);
    result.performance = action_performance(action);

    result.care_day_started =
        state.pet.care_streak != previous_streak;

    result.care_streak = state.pet.care_streak;

    const bool set_new_best_streak =
        state.pet.care_streak > previous_best_streak;

    result.care_milestone_days =
        result.care_day_started && set_new_best_streak
            ? desktop_pet_daily_milestone(state.pet.care_streak)
            : 0U;

    const char *stage_message =
        stage_care_message(state, action);

    result.message =
        stage_message != nullptr
            ? stage_message
            : (result.rewarded
                ? rewarded_message(action)
                : companion_message(action));

    if (core_result.evolution_became_ready) {

        if (state.pet.stage == PetLifeStage::Hatchling) {
            result.message = "UAGU! I'M READY TO GROW!";

        } else if (state.pet.stage == PetLifeStage::Youth) {
            result.message = "OH BUDUUU! I'M GROWING UP!";

        } else {
            result.message = "A NEW ADVENTURE IS WAITING!";
        }
    }

    return result;
}

DesktopPetActionResult spoken_result(const char *message)
{
    DesktopPetActionResult result = {};

    result.changed = true;
    result.message = message;
    result.performance = DesktopPetPerformance::Speaking;

    return result;
}

// ======================================================
// FLORZINHA - Conversations
// ======================================================

DesktopPetActionResult apply_talk(DesktopPetState &state)
{
    const PetDialogueContext current_context =
        pet_dialogue_context_for_state(state.pet);

    const uint32_t random_value =
        static_cast<uint32_t>(state.pet.day) * 2654435761U +
        static_cast<uint32_t>(state.pet.bond) * 97U +
        state.pet.recent_dialogue_ids[0];

    // Let Florzinha express immediate needs first.

    if (current_context != PetDialogueContext::Idle) {

        const PetDialogueEntry *entry =
            pet_dialogue_pick(
                state.pet,
                current_context,
                random_value);

        return spoken_result(
            entry == nullptr
                ? "I'M LISTENING, BUFU."
                : entry->text);
    }

    if (state.pet.stage == PetLifeStage::Youth ||
        state.pet.stage == PetLifeStage::Adult) {

        const bool adult =
            state.pet.stage == PetLifeStage::Adult;

        const bool close_bond =
            state.pet.bond >= 70U;

        switch (state.pet.branch) {

        // Gourmet

        case PetPersonalityBranch::Foodie:

            return spoken_result(
                adult
                    ? (close_bond
                        ? "EVERY MEAL IS SPECIAL WITH YOU."
                        : "I FOUND A DELICIOUS NEW RECIPE.")
                    : (close_bond
                        ? "I SAVED YOU A MELEM SNACK."
                        : "WANT TO SHARE A LITTLE SNACK?"));

        // Sweetheart

        case PetPersonalityBranch::Affectionate:

            return spoken_result(
                adult
                    ? (close_bond
                        ? "FOREVER BULU, FOREVER BUFU."
                        : "THIS HOME FEELS WARM WITH YOU.")
                    : (close_bond
                        ? "YOU'RE MY FAVORITE XUBULU."
                        : "CAN I STAY CLOSE, BUFU?"));

        // Explorer

        case PetPersonalityBranch::Active:

            return spoken_result(
                adult
                    ? (close_bond
                        ? "YOU'RE MY FAVORITE ADVENTURE."
                        : "I FOUND A NEW TRAIL FOR US.")
                    : (close_bond
                        ? "THE BULU BUFU DREAM TEAM!"
                        : "UAGU! READY FOR AN ADVENTURE?"));

        case PetPersonalityBranch::Undecided:
        default:
            break;
        }
    }

    const PetDialogueEntry *entry =
        pet_dialogue_pick(
            state.pet,
            PetDialogueContext::Talk,
            random_value);

    return spoken_result(
        entry == nullptr
            ? "I'M LISTENING, XUBULU."
            : entry->text);
}

// ======================================================
// FLORZINHA - Sleep and waking
// ======================================================

DesktopPetActionResult apply_sleep_toggle(
    DesktopPetState &state,
    bool should_sleep)
{
    const bool sleeping =
        state.pet.activity == PetActivity::Sleeping;

    if (sleeping == should_sleep) {
        return {};
    }

    const PetCoreActionResult core_result =
        pet_core_apply_action(
            state.pet,
            PetCoreAction::Rest,
            active_profile());

    return {
        core_result.changed,
        false,
        0U,
        0U,
        DesktopPetPose::Idle,

        should_sleep
            ? "SWEET BULU DREAMS, BUFU."
            : "UAGU! GOOD MORNING!",

        should_sleep
            ? DesktopPetPerformance::FallingAsleep
            : DesktopPetPerformance::Waking
    };
}

}  // namespace

// ======================================================
// PET NAME
// ======================================================

bool desktop_pet_state_set_name(
    DesktopPetState &state,
    const char *name)
{
    if (name == nullptr) {
        return false;
    }

    char normalized[kDesktopPetNameMaximumLength + 1U] = {};

    size_t output_length = 0U;
    bool pending_space = false;

    for (size_t index = 0U;
         name[index] != '\0' &&
         output_length < kDesktopPetNameMaximumLength;
         ++index) {

        const unsigned char raw =
            static_cast<unsigned char>(name[index]);

        if (raw == ' ') {
            pending_space = output_length > 0U;
            continue;
        }

        if (!std::isalnum(raw)) {
            continue;
        }

        if (pending_space &&
            output_length < kDesktopPetNameMaximumLength - 1U) {

            normalized[output_length++] = ' ';
        }

        pending_space = false;

        normalized[output_length++] =
            static_cast<char>(std::toupper(raw));
    }

    if (output_length == 0U) {
        return false;
    }

    normalized[output_length] = '\0';

    std::memcpy(
        state.name,
        normalized,
        sizeof(state.name));

    return true;
}

bool desktop_pet_state_has_name(const DesktopPetState &state)
{
    return state.name[0] != '\0';
}

// ======================================================
// ENERGY AND SLEEP STATE
// ======================================================

bool desktop_pet_state_requires_sleep(
    const DesktopPetState &state)
{
    return state.pet.stage != PetLifeStage::Egg &&
           state.pet.activity != PetActivity::Sleeping &&
           state.pet.needs.energy == 0U;
}

bool desktop_pet_state_is_low_energy(
    const DesktopPetState &state)
{
    return state.pet.stage != PetLifeStage::Egg &&
           state.pet.activity != PetActivity::Sleeping &&
           state.pet.needs.energy > 0U &&
           state.pet.needs.energy <
               kDesktopPetLowEnergyThreshold;
}

// ======================================================
// PET ACTIONS
// ======================================================

DesktopPetActionResult desktop_pet_state_apply(
    DesktopPetState &state,
    DesktopPetAction action)
{
    if (state.pet.stage == PetLifeStage::Egg &&
        action != DesktopPetAction::Reset) {

        return {};
    }

    switch (action) {

    case DesktopPetAction::Feed:
    case DesktopPetAction::Pet:
    case DesktopPetAction::Play:

        return apply_care(state, action);

    case DesktopPetAction::Talk:

        return apply_talk(state);

    case DesktopPetAction::Sleep:

        return apply_sleep_toggle(state, true);

    case DesktopPetAction::Wake:

        return apply_sleep_toggle(state, false);

    case DesktopPetAction::NextDay:

        desktop_pet_state_advance_day(state);

        return {
            true,
            false,
            0U,
            0U,
            DesktopPetPose::Idle,
            "A NEW BULU DAY TOGETHER!"
        };

    case DesktopPetAction::AddGrowth: {

        DesktopPetActionResult result = {};

        result.changed = true;

        const uint16_t growth_before =
            state.pet.growth;

        const uint16_t growth_limit =
            desktop_pet_state_growth_limit(state);

        const uint16_t growth_remaining =
            state.pet.growth >= growth_limit
                ? 0U
                : static_cast<uint16_t>(
                    growth_limit - state.pet.growth);

        result.growth_delta = static_cast<uint16_t>(
            std::min<uint16_t>(
                30U,
                growth_remaining));

        state.pet.growth = static_cast<uint16_t>(
            state.pet.growth + result.growth_delta);

        pet_core_sanitize(
            state.pet,
            active_profile());

        if (growth_before < growth_limit &&
            state.pet.growth >= growth_limit) {

            if (state.pet.stage == PetLifeStage::Hatchling) {

                result.message = "UAGU! I'M READY TO GROW!";

            } else if (
                state.pet.stage == PetLifeStage::Youth) {

                result.message = "OH BUDUUU! I'M GROWING UP!";

            } else {

                result.message = "A NEW ADVENTURE IS WAITING!";
            }

        } else if (result.growth_delta > 0U) {

            result.message = "MY LITTLE PAWS ARE GROWING!";

        } else {

            result.message = "GROWTH LIMIT REACHED.";
        }

        return result;
    }

    case DesktopPetAction::AddLove: {

        DesktopPetActionResult result = {};

        result.changed = true;

        result.love_delta = static_cast<uint8_t>(
            std::min<uint16_t>(
                20U,
                100U - state.pet.bond));

        state.pet.bond = static_cast<uint8_t>(
            state.pet.bond + result.love_delta);

        result.message = "OH BUDUUU! I FEEL SO LOVED!";

        return result;
    }

    case DesktopPetAction::ReduceEnergy: {

        DesktopPetActionResult result = {};

        result.changed = true;

        const uint8_t reduction =
            std::min<uint8_t>(
                state.pet.needs.energy,
                30U);

        state.pet.needs.energy =
            static_cast<uint8_t>(
                state.pet.needs.energy - reduction);

        if (state.pet.needs.energy == 0U) {

            result.message = "TUCK ME IN, LITTLE BUFU.";

        } else if (
            state.pet.needs.energy <
            kDesktopPetLowEnergyThreshold) {

            result.message = "MY LITTLE PAWS NEED REST.";

        } else {

            result.message = "UAAA... I'M GETTING SLEEPY.";
        }

        return result;
    }

    case DesktopPetAction::Reset:

        state = {};

        return {
            true,
            false,
            0U,
            0U,
            DesktopPetPose::Idle,
            "LET'S BEGIN A NEW ADVENTURE."
        };

    case DesktopPetAction::OpenTest:
    case DesktopPetAction::OpenNameEditor:
    case DesktopPetAction::OpenTutorial:
    case DesktopPetAction::CloseTest:
    case DesktopPetAction::StartOuting:
    case DesktopPetAction::CallHome:
    case DesktopPetAction::ChooseFoodie:
    case DesktopPetAction::ChooseAffectionate:
    case DesktopPetAction::ChooseActive:
    case DesktopPetAction::TapEgg:
    case DesktopPetAction::None:

        return {};
    }

    return {};
}

// ======================================================
// WELCOME FLORZINHA
// Internal hatch identifiers preserved for compatibility
// ======================================================

DesktopPetHatchResult desktop_pet_state_tap_egg(
    DesktopPetState &state)
{
    if (state.pet.stage != PetLifeStage::Egg) {
        return {};
    }

    state.hatch_taps = static_cast<uint8_t>(
        std::min<unsigned>(
            static_cast<unsigned>(state.hatch_taps) + 1U,
            kDesktopPetRequiredHatchTaps));

    if (state.hatch_taps < kDesktopPetRequiredHatchTaps) {

        return {
            true,
            false,
            state.hatch_taps
        };
    }

    // Florzinha starts her life with the original
    // newborn growth and care baseline.

    state.pet = {};

    state.pet.stage = PetLifeStage::Hatchling;

    return {
        true,
        true,
        state.hatch_taps
    };
}

// ======================================================
// DAILY PROGRESSION
// ======================================================

void desktop_pet_state_advance_day(
    DesktopPetState &state)
{
    if (state.pet.stage == PetLifeStage::Egg) {
        return;
    }

#if STICKY_DESKTOP_PET_TEST_MODE

    pet_core_advance_minutes(
        state.pet,
        kDesktopPetTestNeedMinutesPerDay,
        active_profile(),
        false);

#endif

    pet_core_advance_day(state.pet);
}

// ======================================================
// LIFE STAGE EVOLUTION
// ======================================================

DesktopPetEvolutionOutcome desktop_pet_state_evolve_if_ready(
    DesktopPetState &state)
{
    if (state.pet.stage != PetLifeStage::Hatchling &&
        state.pet.stage != PetLifeStage::Child &&
        state.pet.stage != PetLifeStage::Youth) {

        return DesktopPetEvolutionOutcome::None;
    }

    if (!pet_core_can_evolve(
            state.pet,
            active_profile())) {

        return DesktopPetEvolutionOutcome::None;
    }

    if (state.pet.stage == PetLifeStage::Child &&
        state.pet.branch == PetPersonalityBranch::Undecided) {

        const PetPersonalityDecision decision =
            pet_core_personality_decision(state.pet);

        if (decision.choice_required) {

            return DesktopPetEvolutionOutcome::ChoiceRequired;
        }

        if (!pet_core_choose_personality(
                state.pet,
                decision.automatic_branch)) {

            return DesktopPetEvolutionOutcome::None;
        }
    }

    if (!pet_core_evolve(
            state.pet,
            active_profile())) {

        return DesktopPetEvolutionOutcome::None;
    }

    state.pet.activity = PetActivity::Idle;

    return DesktopPetEvolutionOutcome::Evolved;
}

bool desktop_pet_state_choose_youth_branch(
    DesktopPetState &state,
    PetPersonalityBranch branch)
{
    if (state.pet.stage != PetLifeStage::Child ||
        !pet_core_can_evolve(
            state.pet,
            active_profile()) ||
        !pet_core_choose_personality(
            state.pet,
            branch) ||
        !pet_core_evolve(
            state.pet,
            active_profile())) {

        return false;
    }

    state.pet.activity = PetActivity::Idle;

    return true;
}

// ======================================================
// GROWTH LIMITS
// Original game mechanics preserved
// ======================================================

uint16_t desktop_pet_state_growth_limit(
    const DesktopPetState &state)
{
    switch (state.pet.stage) {

    case PetLifeStage::Egg:

        return kDesktopPetHatchlingGrowthLimit;

    case PetLifeStage::Adult:
    case PetLifeStage::Youth:

        return kDesktopPetYouthGrowthLimit;

    case PetLifeStage::Child:

        return kDesktopPetChildGrowthLimit;

    case PetLifeStage::Hatchling:
    default:

        return kDesktopPetHatchlingGrowthLimit;
    }
}

// ======================================================
// FLORZINHA - DISPLAY LIFE STAGE LABELS
// ======================================================

const char *desktop_pet_state_stage_label(
    const DesktopPetState &state)
{
    switch (state.pet.stage) {

    // Before welcoming Florzinha

    case PetLifeStage::Egg:

        return "LITTLE SURPRISE";

    // Newborn dachshund

    case PetLifeStage::Hatchling:

        return "NEWBORN PUP";

    // Puppy

    case PetLifeStage::Child:

        return "PUPPY";

    // Young Florzinha with a developing personality

    case PetLifeStage::Youth:

        switch (state.pet.branch) {

        case PetPersonalityBranch::Foodie:

            return "LITTLE GOURMET";

        case PetPersonalityBranch::Affectionate:

            return "LITTLE SWEETHEART";

        case PetPersonalityBranch::Active:

            return "LITTLE EXPLORER";

        case PetPersonalityBranch::Undecided:
        default:

            return "YOUNG PUP";
        }

    // Adult Florzinha

    case PetLifeStage::Adult:

        switch (state.pet.branch) {

        case PetPersonalityBranch::Foodie:

            return "GOURMET DOG";

        case PetPersonalityBranch::Affectionate:

            return "CUDDLE DOG";

        case PetPersonalityBranch::Active:

            return "ADVENTURER";

        case PetPersonalityBranch::Undecided:
        default:

            return "ADULT DOG";
        }

    // Senior Florzinha

    case PetLifeStage::Elder:

        return "SENIOR DOG";

    default:

        return "NEWBORN PUP";
    }
}

// ======================================================
// MOOD LABELS
// ======================================================

const char *desktop_pet_state_mood_label(
    const DesktopPetState &state)
{
    switch (pet_core_mood(state.pet)) {

    case PetMood::Ecstatic:

        return "ECSTATIC";

    case PetMood::Happy:

        return "HAPPY";

    case PetMood::Content:

        return "CONTENT";

    case PetMood::Neutral:

        return "NEUTRAL";

    case PetMood::Sad:

        return "SAD";

    case PetMood::Upset:

        return "UPSET";

    case PetMood::Miserable:

        return "MISERABLE";

    case PetMood::Hungry:

        return "HUNGRY";

    case PetMood::Tired:

        return "TIRED";
    }

    return "NEUTRAL";
}

// ======================================================
// INTERNAL ACTION NAMES
// Keep unchanged for system compatibility
// ======================================================

const char *desktop_pet_action_name(
    DesktopPetAction action)
{
    switch (action) {

    case DesktopPetAction::TapEgg:
        return "tap_egg";

    case DesktopPetAction::Feed:
        return "feed";

    case DesktopPetAction::Pet:
        return "pet";

    case DesktopPetAction::Talk:
        return "talk";

    case DesktopPetAction::Play:
        return "play";

    case DesktopPetAction::Sleep:
        return "sleep";

    case DesktopPetAction::Wake:
        return "wake";

    case DesktopPetAction::OpenNameEditor:
        return "open_name_editor";

    case DesktopPetAction::OpenTutorial:
        return "open_tutorial";

    case DesktopPetAction::OpenTest:
        return "open_test";

    case DesktopPetAction::CloseTest:
        return "close_test";

    case DesktopPetAction::NextDay:
        return "next_day";

    case DesktopPetAction::AddGrowth:
        return "add_growth";

    case DesktopPetAction::AddLove:
        return "add_love";

    case DesktopPetAction::ReduceEnergy:
        return "reduce_energy";

    case DesktopPetAction::StartOuting:
        return "start_outing";

    case DesktopPetAction::CallHome:
        return "call_home";

    case DesktopPetAction::Reset:
        return "reset";

    case DesktopPetAction::ChooseFoodie:
        return "choose_foodie";

    case DesktopPetAction::ChooseAffectionate:
        return "choose_affectionate";

    case DesktopPetAction::ChooseActive:
        return "choose_active";

    case DesktopPetAction::None:
    default:
        return "none";
    }
}

// ======================================================
// INTERNAL POSE NAMES
// Keep unchanged for asset compatibility
// ======================================================

const char *desktop_pet_pose_name(DesktopPetPose pose)
{
    switch (pose) {

    case DesktopPetPose::Feed:
        return "feed";

    case DesktopPetPose::Pet:
        return "pet";

    case DesktopPetPose::Play:
        return "play";

    case DesktopPetPose::Idle:
    default:
        return "idle";
    }
}
