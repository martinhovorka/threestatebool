/*
 * This file is part of ThreeStateBool.
 *
 * ThreeStateBool - Safe Boolean for C/C++
 * Copyright (C) 2024 Martin Hovorka (hovorka.martin@protonmail.com)
 *
 * ThreeStateBool is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 *
 * ThreeStateBool is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with ThreeStateBool. If not, see <https://www.gnu.org/licenses/>.
 */

#include "../artifacts/include/ThreeStateBool.h"
#include <stdio.h>

// see: https://en.wikipedia.org/wiki/Adder_(electronics)#Full_adder
int tsb_oneBitFullAdder_f(const tsb_boolean_t in_A, const tsb_boolean_t in_B, const tsb_boolean_t in_C,
                          tsb_boolean_t* const out_S, tsb_boolean_t* const out_C)
{
    if ((out_S == NULL) || (out_C == NULL))
    {
        return -1;
    }

    *out_S = XOR(XOR(in_A, in_B), in_C);
    *out_C = OR(AND(XOR(in_A, in_B), in_C), AND(in_A, in_B));
    return 0;
}

int tsb_safeOneBitFullAdder_f(const tsb_boolean_t in_A, const tsb_boolean_t in_B, const tsb_boolean_t in_C,
                              tsb_boolean_t* const out_S, tsb_boolean_t* const out_C, tsb_error_t* const out_E)
{
    if ((out_S == NULL) || (out_C == NULL) || (out_E == NULL))
    {
        return -1;
    }

    *out_S = SXOR(SXOR(in_A, in_B, out_E), in_C, out_E);
    *out_C = SOR(SAND(SXOR(in_A, in_B, out_E), in_C, out_E), SAND(in_A, in_B, out_E), out_E);
    return 0;
}

int main(void)
{
    const tsb_boolean_t A1 = tsb_true_e; // input bit A
    const tsb_boolean_t B1 = tsb_false_e; // input bit B
    const tsb_boolean_t Cin1 = tsb_false_e; // carry in bit
    tsb_boolean_t S = tsb_unknown_e; // sum bit
    tsb_boolean_t Cout = tsb_unknown_e; // carry out bit
    tsb_oneBitFullAdder_f(A1, B1, Cin1, &S, &Cout);
    const tsb_boolean_t A2 = tsb_true_e; // input bit A
    const tsb_boolean_t B2 = tsb_false_e; // input bit B
    const tsb_boolean_t Cin2 = tsb_unknown_e; // carry in bit
    tsb_error_t error = TSB_BOTH_OPERANDS_KNOWN_MASK_cm; // error flags
    tsb_safeOneBitFullAdder_f(A2, B2, Cin2, &S, &Cout, &error);
    printf("S               = %s (%c)\n", tsb_toString_f(S), tsb_toChar_f(S));
    printf("Cout            = %s (%c)\n", tsb_toString_f(Cout), tsb_toChar_f(Cout));
    printf("Operand error   = %d\n", TSB_OPERAND_ERROR_fm(error));
    printf("Operand A error = %d\n", TSB_OPERAND_A_ERROR_fm(error));
    printf("Operand B error = %d\n", TSB_OPERAND_B_ERROR_fm(error));
    return 0;
}
