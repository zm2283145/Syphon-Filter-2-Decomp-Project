#include "sf/recovered.h"

void updateBasicMoveInfo(SfPositionState *state, const SfOffset4 *input, uint8_t vector)
{
    SfOffset4 previous_value, previous_velocity;
    if (!vector) {
        previous_value.word[0] = state->value_00.word[0];
        previous_velocity.word[0] = state->velocity_10.word[0];
        state->value_00.word[0] = input->word[0];
        state->velocity_10.word[0] = (state->value_00.word[0] - previous_value.word[0]) << 12;
        state->acceleration_20.word[0] = state->velocity_10.word[0] - previous_velocity.word[0];
    } else {
        previous_value = state->value_00;
        previous_velocity = state->velocity_10;
        state->value_00 = *input;
        state->velocity_10.word[0] = state->value_00.word[0] - previous_value.word[0];
        state->velocity_10.word[1] = state->value_00.word[1] - previous_value.word[1];
        state->velocity_10.word[2] = state->value_00.word[2] - previous_value.word[2];
        EGSMath_VectorINTtoFIX(state->velocity_10.word, state->velocity_10.word);
        state->acceleration_20.word[0] = state->velocity_10.word[0] - previous_velocity.word[0];
        state->acceleration_20.word[1] = state->velocity_10.word[1] - previous_velocity.word[1];
        state->acceleration_20.word[2] = state->velocity_10.word[2] - previous_velocity.word[2];
    }
}
