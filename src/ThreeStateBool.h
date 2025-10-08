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

#ifndef _THREE_STATE_BOOL_H_
#define _THREE_STATE_BOOL_H_

#ifdef __cplusplus
extern "C"
{
#endif

/**
 * @brief library version string
 *
 */
#define TSB_VERSION_STRING_cm "1.0.0.1"

/**
 * @brief library version string
 *
 */
#define TSB_VERSION_INITIALIZER_cm {1, 0, 0, 1}

/**
 * @brief canonical version description
 *
 */
typedef struct
{
    /// major release; no backwards compatibility
    int major;
    /// minor release; backward compatibility guaranteed
    int minor;
    /// fix of functionality; no functionality changed beside the fix
    int patch;
    /// no changes in core functionality
    int revision;
} tsb_version_s;

/**
 * @brief base type for boolean value and error flags
 *
 */
typedef signed char tsb_baseType_t;

/**
 * @brief base type minimum value
 *
 */
#define TSB_BASETYPE_MIN_cm -128

/**
 * @brief base type maximum value
 *
 */
#define TSB_BASETYPE_MAX_cm 127

/**
 * @brief false value; -86 decimal == 10101010b == 0xAA
 *
 */
#define TSB_FALSE_cm ((tsb_baseType_t)(-86))

/**
 * @brief unknown value; 0 == 00000000b == 0x00
 *
 */
#define TSB_UNKNOWN_cm ((tsb_baseType_t)(0))

/**
 * @brief true value; 85 decimal == 01010101b == 0x55
 *
 */
#define TSB_TRUE_cm ((tsb_baseType_t)(85))

/**
 * @brief enumeration definition for safe(three) state boolean
 *
 */
typedef enum
{
    /// false value -86 decimal == 10101010b == 0xAA
    tsb_false_e = TSB_FALSE_cm,
    /// unknown value; 0 == 00000000b == 0x00
    tsb_unknown_e = TSB_UNKNOWN_cm,
    /// true value; 85 decimal == 01010101b == 0x55
    tsb_true_e = TSB_TRUE_cm
} __attribute__((__packed__)) tsb_boolean_t;

/**
 * @brief byte-type to indicate operands are known or unknown
 *
 */
typedef tsb_baseType_t tsb_error_t;

/**
 * @brief mask indicating that both operands are known
 *
 */
#define TSB_BOTH_OPERANDS_KNOWN_MASK_cm ((tsb_error_t)0x00)

/**
 * @brief mask indicating that first operand is unknown
 *
 */
#define TSB_OPERAND_A_UNKNOWN_MASK_cm ((tsb_error_t)0xF0)

/**
 * @brief mask indicating that second operand is unknown
 *
 */
#define TSB_OPERAND_B_UNKNOWN_MASK_cm ((tsb_error_t)0x0F)

/**
 * @brief representation of true value as string
 *
 */
#define TSB_STRING_TRUE_cm "true"

/**
 * @brief representation of false value as string
 *
 */
#define TSB_STRING_FALSE_cm "false"

/**
 * @brief representation of unknown value as string
 *
 */
#define TSB_STRING_UNKNOWN_cm "unknown"

/**
 * @brief representation of true value as character
 *
 */
#define TSB_CHAR_TRUE_cm 't'

/**
 * @brief representation of false value as character
 *
 */
#define TSB_CHAR_FALSE_cm 'f'

/**
 * @brief representation of unknown value as character
 *
 */
#define TSB_CHAR_UNKNOWN_cm 'u'

/**
 * @brief standard boolean value - true -> 1 as "int"
 *
 */
#define TSB_STDBOOL_TRUE_cm ((int)1)

/**
 * @brief standard boolean value - false -> 0 as "int"
 *
 */
#define TSB_STDBOOL_FALSE_cm ((int)0)

/**
 * @brief Macro returns int 1 if IN_VALUE is true; int 0 otherwise (false or unknown)
 *
 * @param IN_VALUE safe-bool value to check
 * @return int standard bool logic value; 0 -> false; 1 -> true
 */
#define TSB_IS_TRUE_fm(IN_VALUE) ((((tsb_baseType_t)(IN_VALUE)) == TSB_TRUE_cm) ? TSB_STDBOOL_TRUE_cm : TSB_STDBOOL_FALSE_cm)

/**
 * @brief Macro returns int 1 if IN_VALUE is false; int 0 otherwise (true or unknown)
 *
 * @param IN_VALUE safe-bool value to check
 * @return int standard bool logic value; 0 -> false; 1 -> true
 */
#define TSB_IS_FALSE_fm(IN_VALUE) ((((tsb_baseType_t)(IN_VALUE)) == TSB_FALSE_cm) ? TSB_STDBOOL_TRUE_cm : TSB_STDBOOL_FALSE_cm)

/**
 * @brief Macro returns int 1 if IN_VALUE is unknown; int 0 otherwise (true or false)
 *
 * @param IN_VALUE safe-bool value to check
 * @return int standard bool logic value; 0 -> false; 1 -> true
 */
#define TSB_IS_UNKNOWN_fm(IN_VALUE) ((((tsb_baseType_t)(IN_VALUE)) != TSB_TRUE_cm) && (((tsb_baseType_t)(IN_VALUE)) != TSB_FALSE_cm) ? TSB_STDBOOL_TRUE_cm : TSB_STDBOOL_FALSE_cm)

/**
 * @brief Macro returns int 1 if IN_VALUE is false or unknown; int 0 otherwise (true)
 *
 * @param IN_VALUE safe-bool value to check
 * @return int standard bool logic value; 0 -> false; 1 -> true
 */
#define TSB_IS_NOT_TRUE_fm(IN_VALUE) ((((tsb_baseType_t)(IN_VALUE)) != TSB_TRUE_cm) ? TSB_STDBOOL_TRUE_cm : TSB_STDBOOL_FALSE_cm)

/**
 * @brief Macro returns int 1 if IN_VALUE is true or unknown; int 0 otherwise (false)
 *
 * @param IN_VALUE safe-bool value to check
 * @return int standard bool logic value; 0 -> false; 1 -> true
 */
#define TSB_IS_NOT_FALSE_fm(IN_VALUE) ((((tsb_baseType_t)(IN_VALUE)) != TSB_FALSE_cm) ? TSB_STDBOOL_TRUE_cm : TSB_STDBOOL_FALSE_cm)

/**
 * @brief Macro returns int 1 if IN_VALUE is true or false; 0 otherwise (unknown)
 *
 * @param IN_VALUE safe-bool value to check
 * @return int standard bool logic value; 0 -> false; 1 -> true
 */
#define TSB_IS_NOT_UNKNOWN_fm(IN_VALUE) (((((tsb_baseType_t)(IN_VALUE)) == TSB_TRUE_cm) || (((tsb_baseType_t)(IN_VALUE)) == TSB_FALSE_cm)) ? TSB_STDBOOL_TRUE_cm : TSB_STDBOOL_FALSE_cm)

/**
 * @brief Macro returns int 1 if an parameter error ("unknown value") is detected in operand A or operand B
 *
 * @param IN_ERROR error mask (tsb_error_t) returned by safe logic operations
 * @return int standard bool logic value; 0 -> false; 1 -> true
 */
#define TSB_OPERAND_ERROR_fm(IN_ERROR) ((((((tsb_error_t)(IN_ERROR)) & TSB_OPERAND_A_UNKNOWN_MASK_cm) | (((tsb_error_t)(IN_ERROR)) & TSB_OPERAND_B_UNKNOWN_MASK_cm)) != 0) ? TSB_STDBOOL_TRUE_cm : TSB_STDBOOL_FALSE_cm)

/**
 * @brief Macro returns int 1 if an parameter error ("unknown value") is detected in operand A
 *
 * @param IN_ERROR error mask (tsb_error_t) returned by safe logic operations
 * @return int standard bool logic value; 0 -> false; 1 -> true
 */
#define TSB_OPERAND_A_ERROR_fm(IN_ERROR) (((((tsb_error_t)(IN_ERROR)) & TSB_OPERAND_A_UNKNOWN_MASK_cm) != 0) ? TSB_STDBOOL_TRUE_cm : TSB_STDBOOL_FALSE_cm)

/**
 * @brief Macro returns int 1 if an parameter error ("unknown value") is detected in operand B
 *
 * @param IN_ERROR error mask (tsb_error_t) returned by safe logic operations
 * @return int standard bool logic value; 0 -> false; 1 -> true
 */
#define TSB_OPERAND_B_ERROR_fm(IN_ERROR) (((((tsb_error_t)(IN_ERROR)) & TSB_OPERAND_B_UNKNOWN_MASK_cm) != 0) ? TSB_STDBOOL_TRUE_cm : TSB_STDBOOL_FALSE_cm)

/**
 * @brief function returns pointer to version structure
 *
 * @return const tsb_version_s* pointer to version structure; pointer is always non-null
 */
const tsb_version_s* tsb_getVersion_f(void);

/**
 * @brief returns pointer to version null-terminated version string
 *
 * @return const char* pointer to version string; pointer is always non-null
 */
const char* tsb_getVersionStr_f(void);

/**
 * @brief Function returns input parameter A (normalized to 0xAA, 0, 0x55)
 *
 * Complies with truth table:
 *
 * EQ A(f) -> RET(f)
 *
 * EQ A(u) -> RET(u)
 *
 * EQ A(t) -> RET(t)
 *
 * @param in_a input parameter A
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_eq_f(const tsb_boolean_t in_a);

/**
 * @brief Function returns negation of input parameter A
 *
 * Complies with truth table:
 *
 * NOT A(f) -> RET(t)
 *
 * NOT A(u) -> RET(u)
 *
 * NOT A(t) -> RET(f)
 *
 * @param in_a input parameter A
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_not_f(const tsb_boolean_t in_a);

/**
 * @brief Function return logical AND of input parameters A and B
 *
 * Complies with truth table:
 *
 * A(f) AND B(f) -> RET(f)
 *
 * A(f) AND B(u) -> RET(f)
 *
 * A(f) AND B(t) -> RET(f)
 *
 * A(u) AND B(f) -> RET(f)
 *
 * A(u) AND B(u) -> RET(u)
 *
 * A(u) AND B(t) -> RET(u)
 *
 * A(t) AND B(f) -> RET(f)
 *
 * A(t) AND B(u) -> RET(u)
 *
 * A(t) AND B(t) -> RET(t)
 *
 * @param in_a input parameter A
 * @param in_b input parameter B
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_and_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b);

/**
 * @brief Function return logical OR of input parameters A and B
 *
 * Complies with truth table:
 *
 * A(f) OR B(f) -> RET(f)
 *
 * A(f) OR B(u) -> RET(u)
 *
 * A(f) OR B(t) -> RET(t)
 *
 * A(u) OR B(f) -> RET(u)
 *
 * A(u) OR B(u) -> RET(u)
 *
 * A(u) OR B(t) -> RET(t)
 *
 * A(t) OR B(f) -> RET(t)
 *
 * A(t) OR B(u) -> RET(t)
 *
 * A(t) OR B(t) -> RET(t)
 *
 * @param in_a input parameter A
 * @param in_b input parameter B
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_or_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b);

/**
 * @brief Function return logical XOR of input parameters A and B
 *
 * Complies with truth table:
 *
 * A(f) XOR B(f) -> RET(f)
 *
 * A(f) XOR B(u) -> RET(u)
 *
 * A(f) XOR B(t) -> RET(t)
 *
 * A(u) XOR B(f) -> RET(u)
 *
 * A(u) XOR B(u) -> RET(u)
 *
 * A(u) XOR B(t) -> RET(u)
 *
 * A(t) XOR B(f) -> RET(t)
 *
 * A(t) XOR B(u) -> RET(u)
 *
 * A(t) XOR B(t) -> RET(f)
 *
 *
 * @param in_a input parameter A
 * @param in_b input parameter B
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_xor_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b);

/**
 * @brief Function return logical NAND of input parameters A and B
 *
 * Complies with truth table:
 *
 * A(f) NAND B(f) -> RET(t)
 *
 * A(f) NAND B(u) -> RET(t)
 *
 * A(f) NAND B(t) -> RET(t)
 *
 * A(u) NAND B(f) -> RET(t)
 *
 * A(u) NAND B(u) -> RET(u)
 *
 * A(u) NAND B(t) -> RET(u)
 *
 * A(t) NAND B(f) -> RET(t)
 *
 * A(t) NAND B(u) -> RET(u)
 *
 * A(t) NAND B(t) -> RET(f)
  *
 * @param in_a input parameter A
 * @param in_b input parameter B
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_nand_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b);

/**
 * @brief Function return logical NOR of input parameters A and B
 *
 * Complies with truth table:
 *
 * A(f) NOR B(f) -> RET(t)
 *
 * A(f) NOR B(u) -> RET(u)
 *
 * A(f) NOR B(t) -> RET(f)
 *
 * A(u) NOR B(f) -> RET(u)
 *
 * A(u) NOR B(u) -> RET(u)
 *
 * A(u) NOR B(t) -> RET(f)
 *
 * A(t) NOR B(f) -> RET(f)
 *
 * A(t) NOR B(u) -> RET(f)
 *
 * A(t) NOR B(t) -> RET(f)
 *
 * @param in_a input parameter A
 * @param in_b input parameter B
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_nor_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b);

/**
 * @brief Function return logical XNOR of input parameters A and B
 *
 * Complies with truth table:
 *
 * A(f) XNOR B(f) -> RET(t)
 *
 * A(f) XNOR B(u) -> RET(u)
 *
 * A(f) XNOR B(t) -> RET(f)
 *
 * A(u) XNOR B(f) -> RET(u)
 *
 * A(u) XNOR B(u) -> RET(u)
 *
 * A(u) XNOR B(t) -> RET(u)
 *
 * A(t) XNOR B(f) -> RET(f)
 *
 * A(t) XNOR B(u) -> RET(u)
 *
 * A(t) XNOR B(t) -> RET(t)
 *
 * @param in_a input parameter A
 * @param in_b input parameter B
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_xnor_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b);

/**
 * @brief Function returns input parameter A (normalized to 0xAA, 0, 0x55)
 *
 * Complies with truth table:
 *
 * EQ A(f) -> RET(f)
 *
 * EQ A(u) -> RET(u)
 *
 * EQ A(t) -> RET(t)
 *
 * @param in_a input parameter A
 * @param out_error parameter error mask
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_safeEq_f(const tsb_boolean_t in_a, tsb_error_t* const out_error);

/**
 * @brief Function returns negation of input parameter A
 *
 * Complies with truth table:
 *
 * NOT A(f) -> RET(t)
 *
 * NOT A(u) -> RET(u)
 *
 * NOT A(t) -> RET(f)
 *
 * @param in_a input parameter A
 * @param out_error parameter error mask
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_safeNot_f(const tsb_boolean_t in_a, tsb_error_t* const out_error);

/**
 * @brief Function return logical AND of input parameters A and B
 *
 * Complies with truth table:
 *
 * A(f) AND B(f) -> RET(f)
 *
 * A(f) AND B(u) -> RET(f)
 *
 * A(f) AND B(t) -> RET(f)
 *
 * A(u) AND B(f) -> RET(f)
 *
 * A(u) AND B(u) -> RET(u)
 *
 * A(u) AND B(t) -> RET(u)
 *
 * A(t) AND B(f) -> RET(f)
 *
 * A(t) AND B(u) -> RET(u)
 *
 * A(t) AND B(t) -> RET(t)
 *
 * @param in_a input parameter A
 * @param in_b input parameter B
 * @param out_error parameter error mask
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_safeAnd_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b, tsb_error_t* const out_error);

/**
 * @brief Function return logical OR of input parameters A and B
 *
 * Complies with truth table:
 *
 * A(f) OR B(f) -> RET(f)
 *
 * A(f) OR B(u) -> RET(u)
 *
 * A(f) OR B(t) -> RET(t)
 *
 * A(u) OR B(f) -> RET(u)
 *
 * A(u) OR B(u) -> RET(u)
 *
 * A(u) OR B(t) -> RET(t)
 *
 * A(t) OR B(f) -> RET(t)
 *
 * A(t) OR B(u) -> RET(t)
 *
 * A(t) OR B(t) -> RET(t)
 *
 * @param in_a input parameter A
 * @param in_b input parameter B
 * @param out_error parameter error mask
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_safeOr_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b, tsb_error_t* const out_error);

/**
 * @brief Function return logical XOR of input parameters A and B
 *
 * Complies with truth table:
 *
 * A(f) XOR B(f) -> RET(f)
 *
 * A(f) XOR B(u) -> RET(u)
 *
 * A(f) XOR B(t) -> RET(t)
 *
 * A(u) XOR B(f) -> RET(u)
 *
 * A(u) XOR B(u) -> RET(u)
 *
 * A(u) XOR B(t) -> RET(u)
 *
 * A(t) XOR B(f) -> RET(t)
 *
 * A(t) XOR B(u) -> RET(u)
 *
 * A(t) XOR B(t) -> RET(f)
 *
 * @param in_a input parameter A
 * @param in_b input parameter B
 * @param out_error parameter error mask
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_safeXor_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b, tsb_error_t* const out_error);

/**
 * @brief Function return logical NAND of input parameters A and B
 *
 * Complies with truth table:
 *
 * A(f) NAND B(f) -> RET(t)
 *
 * A(f) NAND B(u) -> RET(t)
 *
 * A(f) NAND B(t) -> RET(t)
 *
 * A(u) NAND B(f) -> RET(t)
 *
 * A(u) NAND B(u) -> RET(u)
 *
 * A(u) NAND B(t) -> RET(u)
 *
 * A(t) NAND B(f) -> RET(t)
 *
 * A(t) NAND B(u) -> RET(u)
 *
 * A(t) NAND B(t) -> RET(f)
 *
 * @param in_a input parameter A
 * @param in_b input parameter B
 * @param out_error parameter error mask
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_safeNand_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b, tsb_error_t* const out_error);

/**
 * @brief Function return logical NOR of input parameters A and B
 *
 * Complies with truth table:
 *
 * A(f) NOR B(f) -> RET(t)
 *
 * A(f) NOR B(u) -> RET(u)
 *
 * A(f) NOR B(t) -> RET(f)
 *
 * A(u) NOR B(f) -> RET(u)
 *
 * A(u) NOR B(u) -> RET(u)
 *
 * A(u) NOR B(t) -> RET(f)
 *
 * A(t) NOR B(f) -> RET(f)
 *
 * A(t) NOR B(u) -> RET(f)
 *
 * A(t) NOR B(t) -> RET(f)
 *
 * @param in_a input parameter A
 * @param in_b input parameter B
 * @param out_error parameter error mask
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_safeNor_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b, tsb_error_t* const out_error);

/**
 * @brief Function return logical XNOR of input parameters A and B
 *
 * Complies with truth table:
 *
 * A(f) XNOR B(f) -> RET(t)
 *
 * A(f) XNOR B(u) -> RET(u)
 *
 * A(f) XNOR B(t) -> RET(f)
 *
 * A(u) XNOR B(f) -> RET(u)
 *
 * A(u) XNOR B(u) -> RET(u)
 *
 * A(u) XNOR B(t) -> RET(u)
 *
 * A(t) XNOR B(f) -> RET(f)
 *
 * A(t) XNOR B(u) -> RET(u)
 *
 * A(t) XNOR B(t) -> RET(t)
 *
 * @param in_a input parameter A
 * @param in_b input parameter B
 * @param out_error parameter error mask
 * @return tsb_boolean_t resulting safe-bool value as normalized value - i.e. 0x55 (true), 0xAA (false), 0x00 (unknown)
 */
tsb_boolean_t tsb_safeXnor_f(const tsb_boolean_t in_a, const tsb_boolean_t in_b, tsb_error_t* const out_error);

/**
 * @brief function transforms tsb_boolean_t to standard boolean representation
 *
 * if in_a is tsb_true_e/TSB_TRUE_cm function returns 1
 * if in_a is tsb_false_e/TSB_FALSE_cm function returns 0
 * if in_a is tsb_unknown_e/TSB_UNKNOWN_cm function returns 0 if in_a is 0 or 1 if in_a is non-zero
 *
 * @param in_a input parameter A
 * @return int 0 as false; 1 as true
 */
int tsb_toStdBool_f(const tsb_boolean_t in_a);

/**
 * @brief string representation of tsb_boolean_t
 *
 * if in_a is tsb_true_e/TSB_TRUE_cm function returns string "true"
 * if in_a is tsb_false_e/TSB_FALSE_cm function returns returns string "false"
 * if in_a is tsb_unknown_e/TSB_UNKNOWN_cm function returns "unknown"
 *
 * @param in_a input parameter A
 * @return const char* pointer to string representing the value
 */
const char* tsb_toString_f(const tsb_boolean_t in_a);

/**
 * @brief char representation of tsb_boolean_t
 *
 * if in_a is tsb_true_e/TSB_TRUE_cm function returns char "t"
 * if in_a is tsb_false_e/TSB_FALSE_cm function returns returns char "f"
 * if in_a is tsb_unknown_e/TSB_UNKNOWN_cm function returns char "u"
 *
 * @param in_a input parameter A
 * @return char printable character
 */
char tsb_toChar_f(const tsb_boolean_t in_a);

/**
 * @brief function transforms character to tsb_boolean_t value
 *
 * if character is 't', function returns tsb_true_e/TSB_TRUE_cm
 * if character is 'f', function returns tsb_false_e/TSB_FALSE_cm
 * in all other case function returns tsb_unknown_e/TSB_UNKNOWN_cm
 *
 * @param in_c input character
 * @return tsb_boolean_t tsb_true_e/TSB_TRUE_cm; tsb_false_e/TSB_FALSE_cm; tsb_unknown_e/TSB_UNKNOWN_cm
 */
tsb_boolean_t tsb_fromChar_f(const char in_c);

/**
 * @brief wrapper macro for tsb_eq_f
 *
 * @param IN_A input parameter A
 * @return tsb_boolean_t as a result of logic EQ applied to A
 */
#define EQ(IN_A)          tsb_eq_f((IN_A))

/**
 * @brief wrapper macro for tsb_not_f
 *
 * @param IN_A input parameter A
 * @return tsb_boolean_t as a result of logic NOT applied to A
 */
#define NOT(IN_A)         tsb_not_f((IN_A))

/**
 * @brief wrapper macro for tsb_and_f
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @return tsb_boolean_t as a result of logic AND applied to A and B
 */
#define AND(IN_A, IN_B)   tsb_and_f((IN_A), (IN_B))

/**
 * @brief wrapper macro for tsb_or_f
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @return tsb_boolean_t as a result of logic OR applied to A and B
 */
#define OR(IN_A, IN_B)    tsb_or_f((IN_A), (IN_B))

/**
 * @brief wrapper macro for tsb_xor_f
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @return tsb_boolean_t as a result of logic XOR applied to A and B
 */
#define XOR(IN_A, IN_B)   tsb_xor_f((IN_A), (IN_B))

/**
 * @brief wrapper macro for tsb_nand_f
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @return tsb_boolean_t as a result of logic NAND applied to A and B
 */
#define NAND(IN_A, IN_B)  tsb_nand_f((IN_A), (IN_B))

/**
 * @brief wrapper macro for tsb_nor_f
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @return tsb_boolean_t as a result of logic NOR applied to A and B
 */
#define NOR(IN_A, IN_B)   tsb_nor_f((IN_A), (IN_B))

/**
 * @brief wrapper macro for tsb_xnor_f
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @return tsb_boolean_t as a result of logic XNOR applied to A and B
 */
#define XNOR(IN_A, IN_B)  tsb_xnor_f((IN_A), (IN_B))

/**
 * @brief wrapper macro for tsb_safeEq_f
 *
 * @param IN_A input parameter A
 * @param OUT_ERROR returned error mask to detect unknown values
 * @return tsb_boolean_t as a result of logic NOT applied to A
 */
#define SEQ(IN_A, OUT_ERROR)           tsb_safeEq_f((IN_A), (OUT_ERROR))

/**
 * @brief wrapper macro for tsb_safeNot_f
 *
 * @param IN_A input parameter A
 * @param OUT_ERROR returned error mask to detect unknown values
 * @return tsb_boolean_t as a result of logic NOT applied to A
 */
#define SNOT(IN_A, OUT_ERROR)          tsb_safeNot_f((IN_A), (OUT_ERROR))

/**
 * @brief wrapper macro for tsb_safeAnd_f
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @param OUT_ERROR returned error mask to detect unknown values
 * @return tsb_boolean_t as a result of logic AND applied to A and B
 */
#define SAND(IN_A, IN_B, OUT_ERROR)    tsb_safeAnd_f((IN_A), (IN_B), (OUT_ERROR))

/**
 * @brief wrapper macro for tsb_safeOr_f
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @param OUT_ERROR returned error mask to detect unknown values
 * @return tsb_boolean_t as a result of logic OR applied to A and B
 */
#define SOR(IN_A, IN_B, OUT_ERROR)     tsb_safeOr_f((IN_A), (IN_B), (OUT_ERROR))

/**
 * @brief wrapper macro for tsb_safeXor_f
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @param OUT_ERROR returned error mask to detect unknown values
 * @return tsb_boolean_t as a result of logic XOR applied to A and B
 */
#define SXOR(IN_A, IN_B, OUT_ERROR)    tsb_safeXor_f((IN_A), (IN_B), (OUT_ERROR))

/**
 * @brief wrapper macro for tsb_safeNand_f
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @param OUT_ERROR returned error mask to detect unknown values
 * @return tsb_boolean_t as a result of logic NAND applied to A and B
 */
#define SNAND(IN_A, IN_B, OUT_ERROR)   tsb_safeNand_f((IN_A), (IN_B), (OUT_ERROR))

/**
 * @brief wrapper macro for tsb_safeNor_f
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @param OUT_ERROR returned error mask to detect unknown values
 * @return tsb_boolean_t as a result of logic NOR applied to A and B
 */
#define SNOR(IN_A, IN_B, OUT_ERROR)    tsb_safeNor_f((IN_A), (IN_B), (OUT_ERROR))

/**
 * @brief wrapper macro for tsb_safeXnor_f
 *
 * @param IN_A input parameter A
 * @param IN_B input parameter B
 * @param OUT_ERROR returned error mask to detect unknown values
 * @return tsb_boolean_t as a result of logic XNOR applied to A and B
 */
#define SXNOR(IN_A, IN_B, OUT_ERROR)   tsb_safeXnor_f((IN_A), (IN_B), (OUT_ERROR))

#ifdef __cplusplus
}

#endif

#endif // _THREE_STATE_BOOL_H_
