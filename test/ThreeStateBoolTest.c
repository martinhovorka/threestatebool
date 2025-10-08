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

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>
#include <setjmp.h>
#include <cmocka.h>

#include <ThreeStateBool.h>
#include <string.h>

static void test_tsb_eq_f(void** params)
{
    (void)params;
    assert_int_equal(EQ(tsb_false_e), tsb_false_e);
    assert_int_equal(EQ(tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(EQ(tsb_true_e), tsb_true_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        if (opA == TSB_FALSE_cm)
        {
            assert_int_equal(EQ((tsb_boolean_t) opA), tsb_false_e);
        }
        else if (opA == TSB_TRUE_cm)
        {
            assert_int_equal(EQ((tsb_boolean_t) opA), tsb_true_e);
        }
        else
        {
            assert_int_equal(EQ((tsb_boolean_t) opA), tsb_unknown_e);
        }
    }
}

static void test_tsb_not_f(void** params)
{
    (void)params;
    assert_int_equal(NOT(tsb_false_e), tsb_true_e);
    assert_int_equal(NOT(tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(NOT(tsb_true_e), tsb_false_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        if (opA == TSB_FALSE_cm)
        {
            assert_int_equal(NOT((tsb_boolean_t) opA), tsb_true_e);
        }
        else if (opA == TSB_TRUE_cm)
        {
            assert_int_equal(NOT((tsb_boolean_t) opA), tsb_false_e);
        }
        else
        {
            assert_int_equal(NOT((tsb_boolean_t) opA), tsb_unknown_e);
        }
    }
}

static void test_tsb_and_f(void** params)
{
    (void)params;
    assert_int_equal(AND(tsb_false_e, tsb_false_e), tsb_false_e);
    assert_int_equal(AND(tsb_false_e, tsb_unknown_e), tsb_false_e);
    assert_int_equal(AND(tsb_false_e, tsb_true_e), tsb_false_e);
    assert_int_equal(AND(tsb_unknown_e, tsb_false_e), tsb_false_e);
    assert_int_equal(AND(tsb_unknown_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(AND(tsb_unknown_e, tsb_true_e), tsb_unknown_e);
    assert_int_equal(AND(tsb_true_e, tsb_false_e), tsb_false_e);
    assert_int_equal(AND(tsb_true_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(AND(tsb_true_e, tsb_true_e), tsb_true_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        for (int opB = TSB_BASETYPE_MIN_cm; opB <= TSB_BASETYPE_MAX_cm; ++opB)
        {
            if (opA == TSB_FALSE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(AND(opA, opB), tsb_false_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(AND(opA, opB), tsb_false_e);
                }
                else
                {
                    assert_int_equal(AND(opA, opB), tsb_false_e);
                }
            }
            else if (opA == TSB_TRUE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(AND(opA, opB), tsb_false_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(AND(opA, opB), tsb_true_e);
                }
                else
                {
                    assert_int_equal(AND(opA, opB), tsb_unknown_e);
                }
            }
            else
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(AND(opA, opB), tsb_false_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(AND(opA, opB), tsb_unknown_e);
                }
                else
                {
                    assert_int_equal(AND(opA, opB), tsb_unknown_e);
                }
            }
        }
    }
}

static void test_tsb_or_f(void** params)
{
    (void)params;
    assert_int_equal(OR(tsb_false_e, tsb_false_e), tsb_false_e);
    assert_int_equal(OR(tsb_false_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(OR(tsb_false_e, tsb_true_e), tsb_true_e);
    assert_int_equal(OR(tsb_unknown_e, tsb_false_e), tsb_unknown_e);
    assert_int_equal(OR(tsb_unknown_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(OR(tsb_unknown_e, tsb_true_e), tsb_true_e);
    assert_int_equal(OR(tsb_true_e, tsb_false_e), tsb_true_e);
    assert_int_equal(OR(tsb_true_e, tsb_unknown_e), tsb_true_e);
    assert_int_equal(OR(tsb_true_e, tsb_true_e), tsb_true_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        for (int opB = TSB_BASETYPE_MIN_cm; opB <= TSB_BASETYPE_MAX_cm; ++opB)
        {
            if (opA == TSB_FALSE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(OR(opA, opB), tsb_false_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(OR(opA, opB), tsb_true_e);
                }
                else
                {
                    assert_int_equal(OR(opA, opB), tsb_unknown_e);
                }
            }
            else if (opA == TSB_TRUE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(OR(opA, opB), tsb_true_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(OR(opA, opB), tsb_true_e);
                }
                else
                {
                    assert_int_equal(OR(opA, opB), tsb_true_e);
                }
            }
            else
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(OR(opA, opB), tsb_unknown_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(OR(opA, opB), tsb_true_e);
                }
                else
                {
                    assert_int_equal(OR(opA, opB), tsb_unknown_e);
                }
            }
        }
    }
}

static void test_tsb_xor_f(void** params)
{
    (void)params;
    assert_int_equal(XOR(tsb_false_e, tsb_false_e), tsb_false_e);
    assert_int_equal(XOR(tsb_false_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(XOR(tsb_false_e, tsb_true_e), tsb_true_e);
    assert_int_equal(XOR(tsb_unknown_e, tsb_false_e), tsb_unknown_e);
    assert_int_equal(XOR(tsb_unknown_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(XOR(tsb_unknown_e, tsb_true_e), tsb_unknown_e);
    assert_int_equal(XOR(tsb_true_e, tsb_false_e), tsb_true_e);
    assert_int_equal(XOR(tsb_true_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(XOR(tsb_true_e, tsb_true_e), tsb_false_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        for (int opB = TSB_BASETYPE_MIN_cm; opB <= TSB_BASETYPE_MAX_cm; ++opB)
        {
            if (opA == TSB_FALSE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(XOR(opA, opB), tsb_false_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(XOR(opA, opB), tsb_true_e);
                }
                else
                {
                    assert_int_equal(XOR(opA, opB), tsb_unknown_e);
                }
            }
            else if (opA == TSB_TRUE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(XOR(opA, opB), tsb_true_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(XOR(opA, opB), tsb_false_e);
                }
                else
                {
                    assert_int_equal(XOR(opA, opB), tsb_unknown_e);
                }
            }
            else
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(XOR(opA, opB), tsb_unknown_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(XOR(opA, opB), tsb_unknown_e);
                }
                else
                {
                    assert_int_equal(XOR(opA, opB), tsb_unknown_e);
                }
            }
        }
    }
}

static void test_tsb_nand_f(void** params)
{
    (void)params;
    assert_int_equal(NAND(tsb_false_e, tsb_false_e), tsb_true_e);
    assert_int_equal(NAND(tsb_false_e, tsb_unknown_e), tsb_true_e);
    assert_int_equal(NAND(tsb_false_e, tsb_true_e), tsb_true_e);
    assert_int_equal(NAND(tsb_unknown_e, tsb_false_e), tsb_true_e);
    assert_int_equal(NAND(tsb_unknown_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(NAND(tsb_unknown_e, tsb_true_e), tsb_unknown_e);
    assert_int_equal(NAND(tsb_true_e, tsb_false_e), tsb_true_e);
    assert_int_equal(NAND(tsb_true_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(NAND(tsb_true_e, tsb_true_e), tsb_false_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        for (int opB = TSB_BASETYPE_MIN_cm; opB <= TSB_BASETYPE_MAX_cm; ++opB)
        {
            if (opA == TSB_FALSE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(NAND(opA, opB), tsb_true_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(NAND(opA, opB), tsb_true_e);
                }
                else
                {
                    assert_int_equal(NAND(opA, opB), tsb_true_e);
                }
            }
            else if (opA == TSB_TRUE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(NAND(opA, opB), tsb_true_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(NAND(opA, opB), tsb_false_e);
                }
                else
                {
                    assert_int_equal(NAND(opA, opB), tsb_unknown_e);
                }
            }
            else
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(NAND(opA, opB), tsb_true_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(NAND(opA, opB), tsb_unknown_e);
                }
                else
                {
                    assert_int_equal(NAND(opA, opB), tsb_unknown_e);
                }
            }
        }
    }
}

static void test_tsb_nor_f(void** params)
{
    (void)params;
    assert_int_equal(NOR(tsb_false_e, tsb_false_e), tsb_true_e);
    assert_int_equal(NOR(tsb_false_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(NOR(tsb_false_e, tsb_true_e), tsb_false_e);
    assert_int_equal(NOR(tsb_unknown_e, tsb_false_e), tsb_unknown_e);
    assert_int_equal(NOR(tsb_unknown_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(NOR(tsb_unknown_e, tsb_true_e), tsb_false_e);
    assert_int_equal(NOR(tsb_true_e, tsb_false_e), tsb_false_e);
    assert_int_equal(NOR(tsb_true_e, tsb_unknown_e), tsb_false_e);
    assert_int_equal(NOR(tsb_true_e, tsb_true_e), tsb_false_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        for (int opB = TSB_BASETYPE_MIN_cm; opB <= TSB_BASETYPE_MAX_cm; ++opB)
        {
            if (opA == TSB_FALSE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(NOR(opA, opB), tsb_true_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(NOR(opA, opB), tsb_false_e);
                }
                else
                {
                    assert_int_equal(NOR(opA, opB), tsb_unknown_e);
                }
            }
            else if (opA == TSB_TRUE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(NOR(opA, opB), tsb_false_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(NOR(opA, opB), tsb_false_e);
                }
                else
                {
                    assert_int_equal(NOR(opA, opB), tsb_false_e);
                }
            }
            else
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(NOR(opA, opB), tsb_unknown_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(NOR(opA, opB), tsb_false_e);
                }
                else
                {
                    assert_int_equal(NOR(opA, opB), tsb_unknown_e);
                }
            }
        }
    }
}

static void test_tsb_xnor_f(void** params)
{
    (void)params;
    assert_int_equal(XNOR(tsb_false_e, tsb_false_e), tsb_true_e);
    assert_int_equal(XNOR(tsb_false_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(XNOR(tsb_false_e, tsb_true_e), tsb_false_e);
    assert_int_equal(XNOR(tsb_unknown_e, tsb_false_e), tsb_unknown_e);
    assert_int_equal(XNOR(tsb_unknown_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(XNOR(tsb_unknown_e, tsb_true_e), tsb_unknown_e);
    assert_int_equal(XNOR(tsb_true_e, tsb_false_e), tsb_false_e);
    assert_int_equal(XNOR(tsb_true_e, tsb_unknown_e), tsb_unknown_e);
    assert_int_equal(XNOR(tsb_true_e, tsb_true_e), tsb_true_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        for (int opB = TSB_BASETYPE_MIN_cm; opB <= TSB_BASETYPE_MAX_cm; ++opB)
        {
            if (opA == TSB_FALSE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(XNOR(opA, opB), tsb_true_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(XNOR(opA, opB), tsb_false_e);
                }
                else
                {
                    assert_int_equal(XNOR(opA, opB), tsb_unknown_e);
                }
            }
            else if (opA == TSB_TRUE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(XNOR(opA, opB), tsb_false_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(XNOR(opA, opB), tsb_true_e);
                }
                else
                {
                    assert_int_equal(XNOR(opA, opB), tsb_unknown_e);
                }
            }
            else
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(XNOR(opA, opB), tsb_unknown_e);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(XNOR(opA, opB), tsb_unknown_e);
                }
                else
                {
                    assert_int_equal(XNOR(opA, opB), tsb_unknown_e);
                }
            }
        }
    }
}

static void test_tsb_snot_f(void** params)
{
    (void)params;
    assert_int_equal(SNOT(tsb_false_e, NULL), tsb_true_e);
    assert_int_equal(SNOT(tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SNOT(tsb_true_e, NULL), tsb_false_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        tsb_error_t error = TSB_BOTH_OPERANDS_KNOWN_MASK_cm;

        if (opA == TSB_FALSE_cm)
        {
            assert_int_equal(SNOT(opA, &error), tsb_true_e);
            assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
            assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
            assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
        }
        else if (opA == TSB_TRUE_cm)
        {
            assert_int_equal(SNOT(opA, &error), tsb_false_e);
            assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
            assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
            assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
        }
        else
        {
            assert_int_equal(SNOT(opA, &error), tsb_unknown_e);
            assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
            assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
            assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
        }
    }
}

static void test_tsb_sand_f(void** params)
{
    (void)params;
    assert_int_equal(SAND(tsb_false_e, tsb_false_e, NULL), tsb_false_e);
    assert_int_equal(SAND(tsb_false_e, tsb_unknown_e, NULL), tsb_false_e);
    assert_int_equal(SAND(tsb_false_e, tsb_true_e, NULL), tsb_false_e);
    assert_int_equal(SAND(tsb_unknown_e, tsb_false_e, NULL), tsb_false_e);
    assert_int_equal(SAND(tsb_unknown_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SAND(tsb_unknown_e, tsb_true_e, NULL), tsb_unknown_e);
    assert_int_equal(SAND(tsb_true_e, tsb_false_e, NULL), tsb_false_e);
    assert_int_equal(SAND(tsb_true_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SAND(tsb_true_e, tsb_true_e, NULL), tsb_true_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        for (int opB = TSB_BASETYPE_MIN_cm; opB <= TSB_BASETYPE_MAX_cm; ++opB)
        {
            tsb_error_t error = TSB_BOTH_OPERANDS_KNOWN_MASK_cm;

            if (opA == TSB_FALSE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SAND(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SAND(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else
                {
                    assert_int_equal(SAND(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
            else if (opA == TSB_TRUE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SAND(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SAND(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else
                {
                    assert_int_equal(SAND(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
            else
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SAND(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SAND(opA, opB, &error), tsb_unknown_e);
                }
                else
                {
                    assert_int_equal(SAND(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
        }
    }
}

static void test_tsb_sor_f(void** params)
{
    (void)params;
    assert_int_equal(SOR(tsb_false_e, tsb_false_e, NULL), tsb_false_e);
    assert_int_equal(SOR(tsb_false_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SOR(tsb_false_e, tsb_true_e, NULL), tsb_true_e);
    assert_int_equal(SOR(tsb_unknown_e, tsb_false_e, NULL), tsb_unknown_e);
    assert_int_equal(SOR(tsb_unknown_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SOR(tsb_unknown_e, tsb_true_e, NULL), tsb_true_e);
    assert_int_equal(SOR(tsb_true_e, tsb_false_e, NULL), tsb_true_e);
    assert_int_equal(SOR(tsb_true_e, tsb_unknown_e, NULL), tsb_true_e);
    assert_int_equal(SOR(tsb_true_e, tsb_true_e, NULL), tsb_true_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        for (int opB = TSB_BASETYPE_MIN_cm; opB <= TSB_BASETYPE_MAX_cm; ++opB)
        {
            tsb_error_t error = TSB_BOTH_OPERANDS_KNOWN_MASK_cm;

            if (opA == TSB_FALSE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SOR(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SOR(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else
                {
                    assert_int_equal(SOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
            else if (opA == TSB_TRUE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SOR(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SOR(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else
                {
                    assert_int_equal(SOR(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
            else
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SOR(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
                else
                {
                    assert_int_equal(SOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
        }
    }
}

static void test_tsb_sxor_f(void** params)
{
    (void)params;
    assert_int_equal(SXOR(tsb_false_e, tsb_false_e, NULL), tsb_false_e);
    assert_int_equal(SXOR(tsb_false_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SXOR(tsb_false_e, tsb_true_e, NULL), tsb_true_e);
    assert_int_equal(SXOR(tsb_unknown_e, tsb_false_e, NULL), tsb_unknown_e);
    assert_int_equal(SXOR(tsb_unknown_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SXOR(tsb_unknown_e, tsb_true_e, NULL), tsb_unknown_e);
    assert_int_equal(SXOR(tsb_true_e, tsb_false_e, NULL), tsb_true_e);
    assert_int_equal(SXOR(tsb_true_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SXOR(tsb_true_e, tsb_true_e, NULL), tsb_false_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        for (int opB = TSB_BASETYPE_MIN_cm; opB <= TSB_BASETYPE_MAX_cm; ++opB)
        {
            tsb_error_t error = TSB_BOTH_OPERANDS_KNOWN_MASK_cm;

            if (opA == TSB_FALSE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SXOR(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SXOR(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else
                {
                    assert_int_equal(SXOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
            else if (opA == TSB_TRUE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SXOR(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SXOR(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else
                {
                    assert_int_equal(SXOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
            else
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SXOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SXOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
                else
                {
                    assert_int_equal(SXOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
        }
    }
}

static void test_tsb_snand_f(void** params)
{
    (void)params;
    assert_int_equal(SNAND(tsb_false_e, tsb_false_e, NULL), tsb_true_e);
    assert_int_equal(SNAND(tsb_false_e, tsb_unknown_e, NULL), tsb_true_e);
    assert_int_equal(SNAND(tsb_false_e, tsb_true_e, NULL), tsb_true_e);
    assert_int_equal(SNAND(tsb_unknown_e, tsb_false_e, NULL), tsb_true_e);
    assert_int_equal(SNAND(tsb_unknown_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SNAND(tsb_unknown_e, tsb_true_e, NULL), tsb_unknown_e);
    assert_int_equal(SNAND(tsb_true_e, tsb_false_e, NULL), tsb_true_e);
    assert_int_equal(SNAND(tsb_true_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SNAND(tsb_true_e, tsb_true_e, NULL), tsb_false_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        for (int opB = TSB_BASETYPE_MIN_cm; opB <= TSB_BASETYPE_MAX_cm; ++opB)
        {
            tsb_error_t error = TSB_BOTH_OPERANDS_KNOWN_MASK_cm;

            if (opA == TSB_FALSE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SNAND(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SNAND(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else
                {
                    assert_int_equal(SNAND(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
            else if (opA == TSB_TRUE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SNAND(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SNAND(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else
                {
                    assert_int_equal(SNAND(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
            else
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SNAND(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SNAND(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
                else
                {
                    assert_int_equal(SNAND(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
        }
    }
}

static void test_tsb_snor_f(void** params)
{
    (void)params;
    assert_int_equal(SNOR(tsb_false_e, tsb_false_e, NULL), tsb_true_e);
    assert_int_equal(SNOR(tsb_false_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SNOR(tsb_false_e, tsb_true_e, NULL), tsb_false_e);
    assert_int_equal(SNOR(tsb_unknown_e, tsb_false_e, NULL), tsb_unknown_e);
    assert_int_equal(SNOR(tsb_unknown_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SNOR(tsb_unknown_e, tsb_true_e, NULL), tsb_false_e);
    assert_int_equal(SNOR(tsb_true_e, tsb_false_e, NULL), tsb_false_e);
    assert_int_equal(SNOR(tsb_true_e, tsb_unknown_e, NULL), tsb_false_e);
    assert_int_equal(SNOR(tsb_true_e, tsb_true_e, NULL), tsb_false_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        for (int opB = TSB_BASETYPE_MIN_cm; opB <= TSB_BASETYPE_MAX_cm; ++opB)
        {
            tsb_error_t error = TSB_BOTH_OPERANDS_KNOWN_MASK_cm;

            if (opA == TSB_FALSE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SNOR(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SNOR(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else
                {
                    assert_int_equal(SNOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
            else if (opA == TSB_TRUE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SNOR(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SNOR(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else
                {
                    assert_int_equal(SNOR(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
            else
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SNOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SNOR(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
                else
                {
                    assert_int_equal(SNOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
        }
    }
}

static void test_tsb_sxnor_f(void** params)
{
    (void)params;
    assert_int_equal(SXNOR(tsb_false_e, tsb_false_e, NULL), tsb_true_e);
    assert_int_equal(SXNOR(tsb_false_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SXNOR(tsb_false_e, tsb_true_e, NULL), tsb_false_e);
    assert_int_equal(SXNOR(tsb_unknown_e, tsb_false_e, NULL), tsb_unknown_e);
    assert_int_equal(SXNOR(tsb_unknown_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SXNOR(tsb_unknown_e, tsb_true_e, NULL), tsb_unknown_e);
    assert_int_equal(SXNOR(tsb_true_e, tsb_false_e, NULL), tsb_false_e);
    assert_int_equal(SXNOR(tsb_true_e, tsb_unknown_e, NULL), tsb_unknown_e);
    assert_int_equal(SXNOR(tsb_true_e, tsb_true_e, NULL), tsb_true_e);

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        for (int opB = TSB_BASETYPE_MIN_cm; opB <= TSB_BASETYPE_MAX_cm; ++opB)
        {
            tsb_error_t error = TSB_BOTH_OPERANDS_KNOWN_MASK_cm;

            if (opA == TSB_FALSE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SXNOR(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SXNOR(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else
                {
                    assert_int_equal(SXNOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
            else if (opA == TSB_TRUE_cm)
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SXNOR(opA, opB, &error), tsb_false_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SXNOR(opA, opB, &error), tsb_true_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                }
                else
                {
                    assert_int_equal(SXNOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
            else
            {
                if (opB == TSB_FALSE_cm)
                {
                    assert_int_equal(SXNOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
                else if (opB == TSB_TRUE_cm)
                {
                    assert_int_equal(SXNOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_FALSE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
                else
                {
                    assert_int_equal(SXNOR(opA, opB, &error), tsb_unknown_e);
                    assert_int_equal(TSB_OPERAND_A_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_B_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                    assert_int_equal(TSB_OPERAND_ERROR_fm(error), TSB_STDBOOL_TRUE_cm);
                }
            }
        }
    }
}

static void test_tsb_toStdBool_f(void** params)
{
    (void)params;

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        if (opA == TSB_FALSE_cm)
        {
            assert_int_equal(tsb_toStdBool_f(opA), TSB_STDBOOL_FALSE_cm);
        }
        else if (opA == TSB_TRUE_cm)
        {
            assert_int_equal(tsb_toStdBool_f(opA), TSB_STDBOOL_TRUE_cm);
        }
        else
        {
            if (opA == 0)
            {
                assert_int_equal(tsb_toStdBool_f(opA), TSB_STDBOOL_FALSE_cm);
            }
            else
            {
                assert_int_equal(tsb_toStdBool_f(opA), TSB_STDBOOL_TRUE_cm);
            }
        }
    }
}

static void test_tsb_toString_f(void** params)
{
    (void)params;
    const char* strTrue = TSB_STRING_TRUE_cm;
    const char* strFalse = TSB_STRING_FALSE_cm;
    const char* strUnknown = TSB_STRING_UNKNOWN_cm;

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        if (opA == TSB_FALSE_cm)
        {
            assert_string_equal(tsb_toString_f(opA), strFalse);
        }
        else if (opA == TSB_TRUE_cm)
        {
            assert_string_equal(tsb_toString_f(opA), strTrue);
        }
        else
        {
            assert_string_equal(tsb_toString_f(opA), strUnknown);
        }
    }
}

static void test_tsb_toChar_f(void** params)
{
    (void)params;

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        if (opA == TSB_FALSE_cm)
        {
            assert_int_equal(tsb_toChar_f(opA), TSB_CHAR_FALSE_cm);
        }
        else if (opA == TSB_TRUE_cm)
        {
            assert_int_equal(tsb_toChar_f(opA), TSB_CHAR_TRUE_cm);
        }
        else
        {
            assert_int_equal(tsb_toChar_f(opA), TSB_CHAR_UNKNOWN_cm);
        }
    }
}

static void test_tsb_fromChar_f(void** params)
{
    (void)params;

    for (int opA = 0; opA <= 255; ++opA)
    {
        if (opA == TSB_CHAR_FALSE_cm)
        {
            assert_int_equal(tsb_fromChar_f(opA), tsb_false_e);
        }
        else if (opA == TSB_CHAR_TRUE_cm)
        {
            assert_int_equal(tsb_fromChar_f(opA), tsb_true_e);
        }
        else
        {
            assert_int_equal(tsb_fromChar_f(opA), tsb_unknown_e);
        }
    }
}

static void test_macros_f(void** params)
{
    (void)params;

    for (int opA = TSB_BASETYPE_MIN_cm; opA <= TSB_BASETYPE_MAX_cm; ++opA)
    {
        if (opA == TSB_FALSE_cm)
        {
            assert_int_equal(TSB_IS_TRUE_fm(opA), TSB_STDBOOL_FALSE_cm);
            assert_int_equal(TSB_IS_FALSE_fm(opA), TSB_STDBOOL_TRUE_cm);
            assert_int_equal(TSB_IS_UNKNOWN_fm(opA), TSB_STDBOOL_FALSE_cm);
            assert_int_equal(TSB_IS_NOT_TRUE_fm(opA), TSB_STDBOOL_TRUE_cm);
            assert_int_equal(TSB_IS_NOT_FALSE_fm(opA), TSB_STDBOOL_FALSE_cm);
            assert_int_equal(TSB_IS_NOT_UNKNOWN_fm(opA), TSB_STDBOOL_TRUE_cm);
        }
        else if (opA == TSB_TRUE_cm)
        {
            assert_int_equal(TSB_IS_TRUE_fm(opA), TSB_STDBOOL_TRUE_cm);
            assert_int_equal(TSB_IS_FALSE_fm(opA), TSB_STDBOOL_FALSE_cm);
            assert_int_equal(TSB_IS_UNKNOWN_fm(opA), TSB_STDBOOL_FALSE_cm);
            assert_int_equal(TSB_IS_NOT_TRUE_fm(opA), TSB_STDBOOL_FALSE_cm);
            assert_int_equal(TSB_IS_NOT_FALSE_fm(opA), TSB_STDBOOL_TRUE_cm);
            assert_int_equal(TSB_IS_NOT_UNKNOWN_fm(opA), TSB_STDBOOL_TRUE_cm);
        }
        else
        {
            assert_int_equal(TSB_IS_TRUE_fm(opA), TSB_STDBOOL_FALSE_cm);
            assert_int_equal(TSB_IS_FALSE_fm(opA), TSB_STDBOOL_FALSE_cm);
            assert_int_equal(TSB_IS_UNKNOWN_fm(opA), TSB_STDBOOL_TRUE_cm);
            assert_int_equal(TSB_IS_NOT_TRUE_fm(opA), TSB_STDBOOL_TRUE_cm);
            assert_int_equal(TSB_IS_NOT_FALSE_fm(opA), TSB_STDBOOL_TRUE_cm);
            assert_int_equal(TSB_IS_NOT_UNKNOWN_fm(opA), TSB_STDBOOL_FALSE_cm);
        }
    }
}

void tsb_oneBitFullAdder_f(const tsb_boolean_t in_A, const tsb_boolean_t in_B, const tsb_boolean_t in_C,
                           tsb_boolean_t* const out_S, tsb_boolean_t* const out_C)
{
    if ((out_S == NULL) || (out_C == NULL))
    {
        return;
    }

    *out_S = XOR(XOR(in_A, in_B), in_C);
    *out_C = OR(AND(XOR(in_A, in_B), in_C), AND(in_A, in_B));
}

static void test_adder_f(void** params)
{
    // just some real life test
    (void)params;
    tsb_boolean_t A;
    tsb_boolean_t B;
    tsb_boolean_t C;
    tsb_boolean_t S;
    tsb_boolean_t Cout;
    A = tsb_false_e;
    B = tsb_false_e;
    C = tsb_false_e;
    tsb_oneBitFullAdder_f(A, B, C, &S, &Cout);
    assert_int_equal(Cout, tsb_false_e);
    assert_int_equal(S, tsb_false_e);
    A = tsb_false_e;
    B = tsb_false_e;
    C = tsb_true_e;
    tsb_oneBitFullAdder_f(A, B, C, &S, &Cout);
    assert_int_equal(Cout, tsb_false_e);
    assert_int_equal(S, tsb_true_e);
    A = tsb_false_e;
    B = tsb_true_e;
    C = tsb_false_e;
    tsb_oneBitFullAdder_f(A, B, C, &S, &Cout);
    assert_int_equal(Cout, tsb_false_e);
    assert_int_equal(S, tsb_true_e);
    A = tsb_false_e;
    B = tsb_true_e;
    C = tsb_true_e;
    tsb_oneBitFullAdder_f(A, B, C, &S, &Cout);
    assert_int_equal(Cout, tsb_true_e);
    assert_int_equal(S, tsb_false_e);
    A = tsb_true_e;
    B = tsb_false_e;
    C = tsb_false_e;
    tsb_oneBitFullAdder_f(A, B, C, &S, &Cout);
    assert_int_equal(Cout, tsb_false_e);
    assert_int_equal(S, tsb_true_e);
    A = tsb_true_e;
    B = tsb_false_e;
    C = tsb_true_e;
    tsb_oneBitFullAdder_f(A, B, C, &S, &Cout);
    assert_int_equal(Cout, tsb_true_e);
    assert_int_equal(S, tsb_false_e);
    A = tsb_true_e;
    B = tsb_true_e;
    C = tsb_false_e;
    tsb_oneBitFullAdder_f(A, B, C, &S, &Cout);
    assert_int_equal(Cout, tsb_true_e);
    assert_int_equal(S, tsb_false_e);
    A = tsb_true_e;
    B = tsb_true_e;
    C = tsb_true_e;
    tsb_oneBitFullAdder_f(A, B, C, &S, &Cout);
    assert_int_equal(Cout, tsb_true_e);
    assert_int_equal(S, tsb_true_e);
}

static void test_tsb_getVersion_f(void** params)
{
    (void)params;
    assert_ptr_not_equal(tsb_getVersion_f(), NULL);
    const tsb_version_s test = TSB_VERSION_INITIALIZER_cm;
    const tsb_version_s* version = tsb_getVersion_f();
    assert_int_equal(test.major, version->major);
    assert_int_equal(test.minor, version->minor);
    assert_int_equal(test.patch, version->patch);
    assert_int_equal(test.revision, version->revision);
}

static void test_tsb_getVersionStr_f(void** params)
{
    (void)params;
    assert_ptr_not_equal(tsb_getVersionStr_f(), NULL);
    assert_string_equal(tsb_getVersionStr_f(), TSB_VERSION_STRING_cm);
}

int main(void)
{
    const struct CMUnitTest tests[] =
    {
        cmocka_unit_test(test_tsb_eq_f),
        cmocka_unit_test(test_tsb_not_f),
        cmocka_unit_test(test_tsb_and_f),
        cmocka_unit_test(test_tsb_or_f),
        cmocka_unit_test(test_tsb_xor_f),
        cmocka_unit_test(test_tsb_nand_f),
        cmocka_unit_test(test_tsb_nor_f),
        cmocka_unit_test(test_tsb_xnor_f),
        cmocka_unit_test(test_tsb_snot_f),
        cmocka_unit_test(test_tsb_sand_f),
        cmocka_unit_test(test_tsb_sor_f),
        cmocka_unit_test(test_tsb_sxor_f),
        cmocka_unit_test(test_tsb_snand_f),
        cmocka_unit_test(test_tsb_snor_f),
        cmocka_unit_test(test_tsb_sxnor_f),
        cmocka_unit_test(test_tsb_toStdBool_f),
        cmocka_unit_test(test_tsb_toString_f),
        cmocka_unit_test(test_tsb_toChar_f),
        cmocka_unit_test(test_tsb_fromChar_f),
        cmocka_unit_test(test_macros_f),
        cmocka_unit_test(test_adder_f),
        cmocka_unit_test(test_tsb_getVersion_f),
        cmocka_unit_test(test_tsb_getVersionStr_f)
    };
    return cmocka_run_group_tests(tests, NULL, NULL);
}
