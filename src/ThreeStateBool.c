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

#include "ThreeStateBool.h"

/**
 * @brief macro implementation of setting of error masks for input parameters A and B
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @param OUT_ERROR pointer to output mask for signalling errors
 */
#define TSB_SET_ERROR_AB_fm(IN_A, IN_B, OUT_ERROR) \
    if (OUT_ERROR != ((void*)0)) \
    { \
        *OUT_ERROR = TSB_BOTH_OPERANDS_KNOWN_MASK_cm; \
        if (TSB_IS_UNKNOWN_fm(IN_A)) \
        { \
            *OUT_ERROR |= TSB_OPERAND_A_UNKNOWN_MASK_cm; \
        } \
        if (TSB_IS_UNKNOWN_fm(IN_B)) \
        { \
            *OUT_ERROR |= TSB_OPERAND_B_UNKNOWN_MASK_cm; \
        } \
    }

/**
 * @brief macro implementation of setting of error masks for input parameter A
 *
 * @param IN_A input parameter A
 * @param OUT_ERROR pointer to output mask for signalling errors
 */
#define TSB_SET_ERROR_A_fm(IN_A, OUT_ERROR) \
    if (OUT_ERROR != ((void*)0)) \
    { \
        *OUT_ERROR = TSB_BOTH_OPERANDS_KNOWN_MASK_cm; \
        if (TSB_IS_UNKNOWN_fm(IN_A)) \
        { \
            *OUT_ERROR |= TSB_OPERAND_A_UNKNOWN_MASK_cm; \
        } \
    }

/**
 * @brief macro implementation of logic EQ
 *
 * @param IN_A input parameter A
 * @return tsb_boolean_t as a resulting value for function
 */
#define TSB_EQ_fm(IN_A) \
    switch (IN_A) \
    { \
    case tsb_false_e: \
        return tsb_false_e; \
    case tsb_true_e: \
        return tsb_true_e; \
    default: \
        return tsb_unknown_e; \
    }

/**
 * @brief macro implementation of logic NOT
 *
 * @param IN_A input parameter A
 * @return tsb_boolean_t as a resulting value for function
 */
#define TSB_NOT_fm(IN_A) \
    switch (IN_A) \
    { \
    case tsb_false_e: \
        return tsb_true_e; \
    case tsb_true_e: \
        return tsb_false_e; \
    default: \
        return tsb_unknown_e; \
    }

/**
 * @brief macro implementation of logic AND
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @return tsb_boolean_t as a resulting value for function
 */
#define TSB_AND_fm(IN_A, IN_B) \
    switch (IN_A) \
    { \
    case tsb_false_e: \
        return tsb_false_e; \
    case tsb_true_e: \
        switch (IN_B) \
        { \
            case tsb_false_e: \
                return tsb_false_e; \
            case tsb_true_e: \
                return tsb_true_e; \
            default: \
                return tsb_unknown_e; \
        } \
    default: \
        switch (IN_B) \
        { \
            case tsb_false_e: \
                return tsb_false_e; \
            default: \
                return tsb_unknown_e; \
        } \
    }

/**
 * @brief macro implementation of logic NAND
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @return tsb_boolean_t as a resulting value for function
 */
#define TSB_NAND_fm(IN_A, IN_B) \
    switch (IN_A) \
    { \
    case tsb_false_e: \
        return tsb_true_e; \
    case tsb_true_e: \
        switch (IN_B) \
        { \
            case tsb_false_e: \
                return tsb_true_e; \
            case tsb_true_e: \
                return tsb_false_e; \
            default: \
                return tsb_unknown_e; \
        } \
    default: \
        switch (IN_B) \
        { \
            case tsb_false_e: \
                return tsb_true_e; \
            default: \
                return tsb_unknown_e; \
        } \
    }

/**
 * @brief macro implementation of logic OR
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @return tsb_boolean_t as a resulting value for function
 */
#define TSB_OR_fm(IN_A, IN_B) \
    switch (IN_A) \
    { \
    case tsb_false_e: \
        switch (IN_B) \
        { \
            case tsb_false_e: \
                return tsb_false_e; \
            case tsb_true_e: \
                return tsb_true_e; \
            default: \
                return tsb_unknown_e; \
        } \
    case tsb_true_e: \
        return tsb_true_e; \
    default: \
        switch (IN_B) \
        { \
            case tsb_true_e: \
                return tsb_true_e; \
            default: \
                return tsb_unknown_e; \
        } \
    }

/**
 * @brief macro implementation of logic NOR
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @return tsb_boolean_t as a resulting value for function
 */
#define TSB_NOR_fm(IN_A, IN_B) \
    switch (IN_A) \
    { \
    case tsb_false_e: \
        switch (IN_B) \
        { \
            case tsb_false_e: \
                return tsb_true_e; \
            case tsb_true_e: \
                return tsb_false_e; \
            default: \
                return tsb_unknown_e; \
        } \
    case tsb_true_e: \
        return tsb_false_e; \
    default: \
        switch (IN_B) \
        { \
            case tsb_true_e: \
                return tsb_false_e; \
            default: \
                return tsb_unknown_e; \
        } \
    }

/**
 * @brief macro implementation of logic XOR
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @return tsb_boolean_t as a resulting value for function
 */
#define TSB_XOR_fm(IN_A, IN_B) \
    switch (IN_A) \
    { \
    case tsb_false_e: \
        switch (IN_B) \
        { \
            case tsb_false_e: \
                return tsb_false_e; \
            case tsb_true_e: \
                return tsb_true_e; \
            default: \
                return tsb_unknown_e; \
        } \
    case tsb_true_e: \
        switch (IN_B) \
        { \
            case tsb_false_e: \
                return tsb_true_e; \
            case tsb_true_e: \
                return tsb_false_e; \
            default: \
                return tsb_unknown_e; \
        } \
    default: \
        return tsb_unknown_e; \
    }

/**
 * @brief macro implementation of logic XNOR
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @return tsb_boolean_t as a resulting value for function
 */
#define TSB_XNOR_fm(IN_A, IN_B) \
    switch (IN_A) \
    { \
    case tsb_false_e: \
        switch (IN_B) \
        { \
            case tsb_false_e: \
                return tsb_true_e; \
            case tsb_true_e: \
                return tsb_false_e; \
            default: \
                return tsb_unknown_e; \
        } \
    case tsb_true_e: \
        switch (IN_B) \
        { \
            case tsb_false_e: \
                return tsb_false_e; \
            case tsb_true_e: \
                return tsb_true_e; \
            default: \
                return tsb_unknown_e; \
        } \
    default: \
        return tsb_unknown_e; \
    }

tsb_boolean_t tsb_eq_f(const tsb_boolean_t in_a)
{
    TSB_EQ_fm(in_a);
}

tsb_boolean_t tsb_not_f(const tsb_boolean_t in_a)
{
    TSB_NOT_fm(in_a);
}

tsb_boolean_t tsb_and_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b)
{
    TSB_AND_fm(in_a, in_b);
}

tsb_boolean_t tsb_nand_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b)
{
    TSB_NAND_fm(in_a, in_b);
}

tsb_boolean_t tsb_or_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b)
{
    TSB_OR_fm(in_a, in_b);
}

tsb_boolean_t tsb_nor_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b)
{
    TSB_NOR_fm(in_a, in_b);
}

tsb_boolean_t tsb_xor_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b)
{
    TSB_XOR_fm(in_a, in_b);
}

tsb_boolean_t tsb_xnor_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b)
{
    TSB_XNOR_fm(in_a, in_b);
}

tsb_boolean_t tsb_safeEq_f(const tsb_boolean_t in_a, tsb_error_t* const out_error)
{
    TSB_SET_ERROR_A_fm(in_a, out_error);
    TSB_EQ_fm(in_a);
}

tsb_boolean_t tsb_safeNot_f(const tsb_boolean_t in_a, tsb_error_t* const out_error)
{
    TSB_SET_ERROR_A_fm(in_a, out_error);
    TSB_NOT_fm(in_a);
}

tsb_boolean_t tsb_safeAnd_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b, tsb_error_t* const out_error)
{
    TSB_SET_ERROR_AB_fm(in_a, in_b, out_error);
    TSB_AND_fm(in_a, in_b);
}

tsb_boolean_t tsb_safeNand_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b, tsb_error_t* const out_error)
{
    TSB_SET_ERROR_AB_fm(in_a, in_b, out_error);
    TSB_NAND_fm(in_a, in_b);
}

tsb_boolean_t tsb_safeOr_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b, tsb_error_t* const out_error)
{
    TSB_SET_ERROR_AB_fm(in_a, in_b, out_error);
    TSB_OR_fm(in_a, in_b);
}

tsb_boolean_t tsb_safeNor_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b, tsb_error_t* const out_error)
{
    TSB_SET_ERROR_AB_fm(in_a, in_b, out_error);
    TSB_NOR_fm(in_a, in_b);
}

tsb_boolean_t tsb_safeXor_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b, tsb_error_t* const out_error)
{
    TSB_SET_ERROR_AB_fm(in_a, in_b, out_error);
    TSB_XOR_fm(in_a, in_b);
}

tsb_boolean_t tsb_safeXnor_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b, tsb_error_t* const out_error)
{
    TSB_SET_ERROR_AB_fm(in_a, in_b, out_error);
    TSB_XNOR_fm(in_a, in_b);
}

int tsb_toStdBool_f(const tsb_boolean_t in_a)
{
    switch (in_a)
    {
        case tsb_false_e:
            return TSB_STDBOOL_FALSE_cm;

        case tsb_true_e:
            return TSB_STDBOOL_TRUE_cm;

        default:
            return ((in_a == 0) ? TSB_STDBOOL_FALSE_cm : TSB_STDBOOL_TRUE_cm);
    }
}

const char* tsb_toString_f(const tsb_boolean_t in_a)
{
    static const char* strTrue = TSB_STRING_TRUE_cm;
    static const char* strFalse = TSB_STRING_FALSE_cm;
    static const char* strUnknown = TSB_STRING_UNKNOWN_cm;

    switch (in_a)
    {
        case tsb_false_e:
            return strFalse;

        case tsb_true_e:
            return strTrue;

        default:
            return strUnknown;
    }
}

char tsb_toChar_f(const tsb_boolean_t in_a)
{
    switch (in_a)
    {
        case tsb_false_e:
            return TSB_CHAR_FALSE_cm;

        case tsb_true_e:
            return TSB_CHAR_TRUE_cm;

        default:
            return TSB_CHAR_UNKNOWN_cm;
    }
}

tsb_boolean_t tsb_fromChar_f(const char in_c)
{
    switch (in_c)
    {
        case TSB_CHAR_FALSE_cm:
            return tsb_false_e;

        case TSB_CHAR_TRUE_cm:
            return tsb_true_e;

        default:
            return tsb_unknown_e;
    }
}

const tsb_version_s* tsb_getVersion_f(void)
{
    static const tsb_version_s version = TSB_VERSION_INITIALIZER_cm;
    return &version;
}

const char* tsb_getVersionStr_f(void)
{
    static const char* version = TSB_VERSION_STRING_cm;
    return version;
}
