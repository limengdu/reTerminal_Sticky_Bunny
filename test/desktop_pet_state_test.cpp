#include <cassert>
#include <cstring>

#include "desktop_pet_state.h"
#include "pet_dialogue.h"

namespace {
bool matches_dialogue(const char *text, PetDialogueContext context, uint8_t bond)
{
    size_t count = 0;
    const auto *entries = pet_dialogue_entries(count);
    for (size_t i = 0; i < count; ++i) {
        const auto &entry = entries[i];
        if (entry.context == context && bond >= entry.minimum_bond &&
            bond <= entry.maximum_bond && std::strcmp(entry.text, text) == 0) {
            return true;
        }
    }
    return false;
}
}  // namespace

int main()
{
    DesktopPetState state = {};
    assert(state.version == kDesktopPetStateVersion);
    assert(state.version == 7U);
    assert(state.pet.stage == PetLifeStage::Egg);
    assert(state.hatch_taps == 0U);
    assert(state.outing_plan.decision_day_key == 0U);
    assert(!desktop_pet_state_has_name(state));
    assert(state.pet.growth == 10U);
    assert(state.pet.bond == 18U);
    assert(state.pet.day == 1U);
    assert(state.pet.needs.food == 80U);
    assert(std::strcmp(desktop_pet_state_mood_label(state), "HAPPY") == 0);

    DesktopPetState naming_state = {};
    assert(!desktop_pet_state_set_name(naming_state, "   "));
    assert(!desktop_pet_state_set_name(naming_state, "***"));
    assert(desktop_pet_state_set_name(naming_state,
                                      "  little   bun  "));
    assert(std::strcmp(naming_state.name, "LITTLE BUN") == 0);
    assert(desktop_pet_state_has_name(naming_state));
    assert(desktop_pet_state_set_name(naming_state, "ABCDEFGHIJKL"));
    assert(std::strcmp(naming_state.name, "ABCDEFGHIJ") == 0);
    assert(!desktop_pet_state_apply(state, DesktopPetAction::Feed).changed);
    desktop_pet_state_advance_day(state);
    assert(state.pet.day == 1U);

    const DesktopPetHatchResult first_tap =
        desktop_pet_state_tap_egg(state);
    assert(first_tap.changed && !first_tap.hatched);
    assert(first_tap.tap_count == 1U);
    assert(state.pet.stage == PetLifeStage::Egg);
    const DesktopPetHatchResult second_tap =
        desktop_pet_state_tap_egg(state);
    assert(second_tap.changed && !second_tap.hatched);
    assert(second_tap.tap_count == 2U);
    const DesktopPetHatchResult third_tap =
        desktop_pet_state_tap_egg(state);
    assert(third_tap.changed && third_tap.hatched);
    assert(third_tap.tap_count == kDesktopPetRequiredHatchTaps);
    assert(state.pet.stage == PetLifeStage::Hatchling);
    assert(!desktop_pet_state_tap_egg(state).changed);

    DesktopPetState streak_state = {};
    streak_state.pet.stage = PetLifeStage::Hatchling;
    for (uint16_t expected_day = 1U; expected_day <= 3U;
         ++expected_day) {
        const DesktopPetActionResult care = desktop_pet_state_apply(
            streak_state, DesktopPetAction::Pet);
        assert(care.care_day_started);
        assert(care.care_streak == expected_day);
        assert(care.care_milestone_days ==
               (expected_day == 3U ? 3U : 0U));
        const DesktopPetActionResult same_day_care =
            desktop_pet_state_apply(
                streak_state, DesktopPetAction::Feed);
        assert(!same_day_care.care_day_started);
        assert(same_day_care.care_streak == expected_day);
        if (expected_day < 3U) {
            desktop_pet_state_advance_day(streak_state);
        }
    }

    // Rebuilding a broken streak does not replay an earned milestone.
    // 连续记录中断后再次达到相同天数，不会重复播放已经获得的里程碑。
    desktop_pet_state_advance_day(streak_state);
    desktop_pet_state_advance_day(streak_state);
    for (uint16_t rebuilt_day = 1U; rebuilt_day <= 7U; ++rebuilt_day) {
        const DesktopPetActionResult care = desktop_pet_state_apply(
            streak_state, DesktopPetAction::Pet);
        assert(care.care_streak == rebuilt_day);
        if (rebuilt_day == 3U) {
            assert(care.care_milestone_days == 0U);
        } else if (rebuilt_day == 7U) {
            assert(care.care_milestone_days == 7U);
        }
        if (rebuilt_day < 7U) {
            desktop_pet_state_advance_day(streak_state);
        }
    }
    assert(streak_state.pet.best_care_streak == 7U);

    DesktopPetState sleep_state = {};
    sleep_state.pet.stage = PetLifeStage::Hatchling;
    sleep_state.pet.needs.energy = 20U;
    assert(!desktop_pet_state_requires_sleep(sleep_state));
    assert(!desktop_pet_state_is_low_energy(sleep_state));
    sleep_state.pet.needs.energy = 0U;
    assert(desktop_pet_state_requires_sleep(sleep_state));
    assert(!desktop_pet_state_is_low_energy(sleep_state));
    sleep_state.pet.needs.energy = 1U;
    assert(!desktop_pet_state_requires_sleep(sleep_state));
    assert(desktop_pet_state_is_low_energy(sleep_state));
    sleep_state.pet.needs.energy = 9U;
    assert(desktop_pet_state_is_low_energy(sleep_state));
    sleep_state.pet.needs.energy = kDesktopPetLowEnergyThreshold;
    assert(!desktop_pet_state_is_low_energy(sleep_state));
    sleep_state.pet.needs.energy = 20U;
    const DesktopPetActionResult sleep_result =
        desktop_pet_state_apply(sleep_state, DesktopPetAction::Sleep);
    assert(sleep_result.changed);
    assert(sleep_state.pet.activity == PetActivity::Sleeping);
    sleep_state.pet.needs.energy = 0U;
    assert(!desktop_pet_state_requires_sleep(sleep_state));
    assert(!desktop_pet_state_is_low_energy(sleep_state));
    assert(!desktop_pet_state_apply(
        sleep_state, DesktopPetAction::Sleep).changed);
    const DesktopPetActionResult wake_result =
        desktop_pet_state_apply(sleep_state, DesktopPetAction::Wake);
    assert(wake_result.changed);
    assert(sleep_state.pet.activity == PetActivity::Idle);
    assert(desktop_pet_state_requires_sleep(sleep_state));
    assert(std::strcmp(wake_result.message,
                       "UAGU! GOOD MORNING!") == 0);
    sleep_state.pet.needs.energy = 1U;
    assert(!desktop_pet_state_requires_sleep(sleep_state));
    assert(desktop_pet_state_is_low_energy(sleep_state));
    sleep_state.pet.needs.energy = 80U;
    assert(desktop_pet_state_apply(
        sleep_state, DesktopPetAction::ReduceEnergy).changed);
    assert(sleep_state.pet.needs.energy == 50U);
    sleep_state.pet.needs.energy = 39U;
    const DesktopPetActionResult low_energy_result =
        desktop_pet_state_apply(sleep_state,
                                DesktopPetAction::ReduceEnergy);
    assert(low_energy_result.changed);
    assert(sleep_state.pet.needs.energy == 9U);
    assert(desktop_pet_state_is_low_energy(sleep_state));
    assert(std::strcmp(low_energy_result.message,
                       "MY LITTLE PAWS NEED REST.") == 0);

    const DesktopPetActionResult add_growth =
        desktop_pet_state_apply(state, DesktopPetAction::AddGrowth);
    assert(std::strcmp(add_growth.message, "UAGU! I'M READY TO GROW!") == 0);
    const DesktopPetActionResult add_growth_again =
        desktop_pet_state_apply(state, DesktopPetAction::AddGrowth);
    assert(std::strcmp(add_growth_again.message,
                       "GROWTH LIMIT REACHED.") == 0);
    assert(desktop_pet_state_evolve_if_ready(state) ==
           DesktopPetEvolutionOutcome::Evolved);
    assert(state.pet.stage == PetLifeStage::Child);
    assert(desktop_pet_state_growth_limit(state) ==
           kDesktopPetChildGrowthLimit);
    assert(std::strcmp(desktop_pet_state_stage_label(state), "PUPPY") == 0);
    const DesktopPetActionResult child_growth =
        desktop_pet_state_apply(state, DesktopPetAction::AddGrowth);
    assert(child_growth.growth_delta == 30U);
    assert(state.pet.growth == 60U);

    DesktopPetState waiting_to_grow = {};
    waiting_to_grow.pet.stage = PetLifeStage::Hatchling;
    waiting_to_grow.pet.needs.food = 20U;
    desktop_pet_state_apply(waiting_to_grow, DesktopPetAction::AddGrowth);
    assert(desktop_pet_state_evolve_if_ready(waiting_to_grow) ==
           DesktopPetEvolutionOutcome::None);
    desktop_pet_state_apply(waiting_to_grow, DesktopPetAction::Feed);
    assert(desktop_pet_state_evolve_if_ready(waiting_to_grow) ==
           DesktopPetEvolutionOutcome::Evolved);
    assert(waiting_to_grow.pet.stage == PetLifeStage::Child);

    DesktopPetState automatic_youth = {};
    automatic_youth.pet.stage = PetLifeStage::Child;
    automatic_youth.pet.growth = kDesktopPetChildGrowthLimit;
    automatic_youth.pet.needs = {80U, 80U, 80U, 80U};
    automatic_youth.pet.foodie_score = 12U;
    automatic_youth.pet.affectionate_score = 6U;
    automatic_youth.pet.active_score = 3U;
    assert(desktop_pet_state_evolve_if_ready(automatic_youth) ==
           DesktopPetEvolutionOutcome::Evolved);
    assert(automatic_youth.pet.stage == PetLifeStage::Youth);
    assert(automatic_youth.pet.branch == PetPersonalityBranch::Foodie);
    assert(desktop_pet_state_growth_limit(automatic_youth) ==
           kDesktopPetYouthGrowthLimit);
    assert(std::strcmp(desktop_pet_state_stage_label(automatic_youth),
                       "LITTLE GOURMET") == 0);
    automatic_youth.pet.growth = kDesktopPetYouthGrowthLimit;
    assert(desktop_pet_state_evolve_if_ready(automatic_youth) ==
           DesktopPetEvolutionOutcome::Evolved);
    assert(automatic_youth.pet.stage == PetLifeStage::Adult);
    assert(automatic_youth.pet.branch == PetPersonalityBranch::Foodie);
    assert(desktop_pet_state_growth_limit(automatic_youth) ==
           kDesktopPetYouthGrowthLimit);
    assert(std::strcmp(desktop_pet_state_stage_label(automatic_youth),
                       "GOURMET DOG") == 0);
    assert(desktop_pet_state_evolve_if_ready(automatic_youth) ==
           DesktopPetEvolutionOutcome::None);

    const uint16_t adult_growth = automatic_youth.pet.growth;
    const DesktopPetActionResult adult_feed = desktop_pet_state_apply(
        automatic_youth, DesktopPetAction::Feed);
    assert(adult_feed.changed);
    assert(adult_feed.growth_delta == 0U);
    assert(automatic_youth.pet.growth == adult_growth);
    assert(std::strcmp(adult_feed.message,
                       "A GOURMET ALWAYS EATS WELL!") == 0);
    const DesktopPetActionResult adult_talk = desktop_pet_state_apply(
        automatic_youth, DesktopPetAction::Talk);
    assert(std::strcmp(adult_talk.message,
                       "I FOUND A DELICIOUS NEW RECIPE.") == 0);

    DesktopPetState waiting_youth = {};
    waiting_youth.pet.stage = PetLifeStage::Youth;
    waiting_youth.pet.branch = PetPersonalityBranch::Active;
    waiting_youth.pet.growth = kDesktopPetYouthGrowthLimit;
    waiting_youth.pet.needs = {20U, 80U, 80U, 80U};
    assert(desktop_pet_state_evolve_if_ready(waiting_youth) ==
           DesktopPetEvolutionOutcome::None);
    desktop_pet_state_apply(waiting_youth, DesktopPetAction::Feed);
    assert(desktop_pet_state_evolve_if_ready(waiting_youth) ==
           DesktopPetEvolutionOutcome::Evolved);
    assert(waiting_youth.pet.stage == PetLifeStage::Adult);
    assert(std::strcmp(desktop_pet_state_stage_label(waiting_youth),
                       "ADVENTURER") == 0);

    DesktopPetState chosen_youth = {};
    chosen_youth.pet.stage = PetLifeStage::Child;
    chosen_youth.pet.growth = kDesktopPetChildGrowthLimit;
    chosen_youth.pet.needs = {80U, 80U, 80U, 80U};
    chosen_youth.pet.foodie_score = 6U;
    chosen_youth.pet.affectionate_score = 6U;
    assert(desktop_pet_state_evolve_if_ready(chosen_youth) ==
           DesktopPetEvolutionOutcome::ChoiceRequired);
    assert(chosen_youth.pet.stage == PetLifeStage::Child);
    assert(desktop_pet_state_choose_youth_branch(
        chosen_youth, PetPersonalityBranch::Affectionate));
    assert(chosen_youth.pet.stage == PetLifeStage::Youth);
    assert(std::strcmp(desktop_pet_state_stage_label(chosen_youth),
                       "LITTLE SWEETHEART") == 0);
    assert(!desktop_pet_state_choose_youth_branch(
        chosen_youth, PetPersonalityBranch::Active));
    state = {};
    state.pet.stage = PetLifeStage::Hatchling;
    state.hatch_taps = kDesktopPetRequiredHatchTaps;

    const DesktopPetActionResult feed =
        desktop_pet_state_apply(state, DesktopPetAction::Feed);
    assert(feed.changed);
    assert(feed.rewarded);
    assert(feed.pose == DesktopPetPose::Feed);
    assert(feed.performance == DesktopPetPerformance::Eating);
    assert(feed.growth_delta == 20U);
    assert(feed.love_delta == 5U);
    assert(state.pet.growth == kDesktopPetHatchlingGrowthLimit);
    assert(state.pet.bond == 23U);
    assert(state.pet.needs.food == 100U);
    assert(state.pet.foodie_score == 3U);
    assert(std::strcmp(feed.message, "UAGU! I'M READY TO GROW!") == 0);

    DesktopPetState child_state = {};
    child_state.pet.stage = PetLifeStage::Child;
    child_state.pet.growth = kDesktopPetHatchlingGrowthLimit;
    const DesktopPetActionResult child_feed =
        desktop_pet_state_apply(child_state, DesktopPetAction::Feed);
    assert(matches_dialogue(child_feed.message, PetDialogueContext::Feed,
                            child_state.pet.bond));

    const DesktopPetActionResult second_feed =
        desktop_pet_state_apply(state, DesktopPetAction::Feed);
    assert(second_feed.rewarded);
    assert(second_feed.growth_delta == 0U);
    assert(second_feed.love_delta == 5U);
    assert(state.pet.foodie_score == 6U);
    assert(std::strcmp(second_feed.message,
                       "UAGU! THAT WAS DELICIOUS!") == 0);

    const DesktopPetActionResult third_feed =
        desktop_pet_state_apply(state, DesktopPetAction::Feed);
    assert(!third_feed.rewarded);
    assert(third_feed.growth_delta == 0U);
    assert(third_feed.love_delta == 0U);

    const DesktopPetActionResult pet =
        desktop_pet_state_apply(state, DesktopPetAction::Pet);
    assert(pet.rewarded);
    assert(pet.pose == DesktopPetPose::Pet);
    assert(pet.performance == DesktopPetPerformance::ReceivingPet);
    assert(pet.love_delta == 10U);
    assert(state.pet.affectionate_score == 2U);
    assert(std::strcmp(pet.message, "OH BUDUUU! SO MELEM!") == 0);

    const DesktopPetActionResult play =
        desktop_pet_state_apply(state, DesktopPetAction::Play);
    assert(play.rewarded);
    assert(play.pose == DesktopPetPose::Play);
    assert(play.performance == DesktopPetPerformance::Playing);
    assert(state.pet.active_score == 6U);

    DesktopPetState talk_state = {};
    talk_state.pet.stage = PetLifeStage::Hatchling;
    const uint16_t growth_before_talk = talk_state.pet.growth;
    const uint8_t love_before_talk = talk_state.pet.bond;
    const char *talk_lines[6] = {};
    for (size_t index = 0U; index < 6U; ++index) {
        const DesktopPetActionResult talk = desktop_pet_state_apply(
            talk_state, DesktopPetAction::Talk);
        assert(talk.changed);
        assert(!talk.rewarded);
        assert(talk.pose == DesktopPetPose::Idle);
        assert(talk.performance == DesktopPetPerformance::Speaking);
        assert(talk.message != nullptr);
        talk_lines[index] = talk.message;
        for (size_t earlier = 0U; earlier < index; ++earlier) {
            assert(std::strcmp(talk_lines[index], talk_lines[earlier]) != 0);
        }
    }
    assert(talk_state.pet.growth == growth_before_talk);
    assert(talk_state.pet.bond == love_before_talk);

    talk_state.pet.bond = 50U;
    std::memset(talk_state.pet.recent_dialogue_ids,
                0,
                sizeof(talk_state.pet.recent_dialogue_ids));
    const DesktopPetActionResult familiar_talk = desktop_pet_state_apply(
        talk_state, DesktopPetAction::Talk);
    assert(matches_dialogue(familiar_talk.message, PetDialogueContext::Talk,
                            talk_state.pet.bond));

    talk_state.pet.bond = 80U;
    std::memset(talk_state.pet.recent_dialogue_ids,
                0,
                sizeof(talk_state.pet.recent_dialogue_ids));
    const DesktopPetActionResult close_talk = desktop_pet_state_apply(
        talk_state, DesktopPetAction::Talk);
    assert(matches_dialogue(close_talk.message, PetDialogueContext::Talk,
                            talk_state.pet.bond));

    DesktopPetState urgent_talk_state = {};
    urgent_talk_state.pet.stage = PetLifeStage::Youth;
    urgent_talk_state.pet.branch = PetPersonalityBranch::Foodie;
    urgent_talk_state.pet.needs.food = 20U;
    const DesktopPetActionResult hungry_talk = desktop_pet_state_apply(
        urgent_talk_state, DesktopPetAction::Talk);
    assert(matches_dialogue(hungry_talk.message, PetDialogueContext::Hungry,
                            urgent_talk_state.pet.bond));

    urgent_talk_state.pet.needs.food = 80U;
    urgent_talk_state.pet.needs.energy = 20U;
    const DesktopPetActionResult tired_talk = desktop_pet_state_apply(
        urgent_talk_state, DesktopPetAction::Talk);
    assert(matches_dialogue(tired_talk.message, PetDialogueContext::Tired,
                            urgent_talk_state.pet.bond));

    desktop_pet_state_advance_day(state);
    assert(state.pet.day == 2U);
    assert(state.pet.needs.food == 76U);
    assert(state.pet.feed_count_today == 0U);
    assert(state.pet.pet_count_today == 0U);
    assert(state.pet.play_count_today == 0U);
    assert(state.pet.growth_earned_today == 0U);
    assert(state.pet.bond_earned_today == 0U);

    desktop_pet_state_advance_day(state);
    desktop_pet_state_advance_day(state);
    assert(state.pet.needs.food == 36U);
    desktop_pet_state_advance_day(state);
    assert(state.pet.needs.food == 16U);
    assert(std::strcmp(desktop_pet_state_mood_label(state), "HUNGRY") == 0);
    desktop_pet_state_apply(state, DesktopPetAction::Feed);
    assert(state.pet.needs.food == 46U);
    assert(std::strcmp(desktop_pet_state_mood_label(state), "HUNGRY") != 0);

    const DesktopPetActionResult reset =
        desktop_pet_state_apply(state, DesktopPetAction::Reset);
    assert(reset.changed);
    assert(state.pet.growth == 10U);
    assert(state.pet.bond == 18U);
    assert(state.pet.day == 1U);
    assert(state.pet.needs.food == 80U);
    assert(state.pet.stage == PetLifeStage::Egg);
    assert(state.hatch_taps == 0U);
    return 0;
}
