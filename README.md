# ThreeStateBool - Safe Boolean for C/C++

## Description

Library contains implementation of Three-State Boolean for C and C++ (for more information about three state logic see <https://en.wikipedia.org/wiki/Three-valued_logic>).

Standard C implementation considers "0" as a _"logic false"_ and _"non-0"_ values _"logic true"_. This construct may not be sufficiently robust for mission critical systems and/or in situations, when a function/method returns value  that considers three return states, i.e. true, false and error state.

Library implements following logic values:

- logic **false** as signed value: ```0xAA``` (10101010b, -86 dec., size 1 byte)
- logic **unknown** as signed value: ```0x00``` (00000000b, 0 dec., size 1 byte)
- logic **true** as as signed value: ```0x55``` (01010101b, 85 dec., size 1 byte)

Library includes implementation following logic operation:

- ```EQ(_value_a_)``` &#8594; _3-state-boolean_
- ```NOT(_value_a_)``` &#8594; _3-state-boolean_
- ```AND(_value_a_, _value_b_)``` &#8594; _3-state-boolean_
- ```OR(_value_a_, _value_b_)``` &#8594; _3-state-boolean_
- ```XOR(_value_a_, _value_b_)``` &#8594; _3-state-boolean_
- ```NAND(_value_a_, _value_b_)``` &#8594; _3-state-boolean_
- ```NOR(_value_a_, _value_b_)``` &#8594; _3-state-boolean_
- ```XNOR(_value_a_, _value_b_)``` &#8594; _3-state-boolean_

In addition, _"safe"_ operations (i.e. with _unknown_ value detection on logic operands) are included:

- ```SEQ(_value_a_, _error_)``` &#8594; _3-state-boolean_
- ```SNOT(_value_a_, _error_)``` &#8594; _3-state-boolean_
- ```SAND(_value_a_, _value_b_, _error_)``` &#8594; _3-state-boolean_
- ```SOR(_value_a_, _value_b_, _error_)``` &#8594; _3-state-boolean_
- ```SXOR(_value_a_, _value_b_, _error_)``` &#8594; _3-state-boolean_
- ```SNAND(_value_a_, _value_b_, _error_)``` &#8594; _3-state-boolean_
- ```SNOR(_value_a_, _value_b_, _error_)``` &#8594; _3-state-boolean_
- ```SXNOR(_value_a_, _value_b_, _error_)``` &#8594; _3-state-boolean_

### Truth tables for implemented logic operations

#### **EQ(A) - Equality**

|A|EQ(A)|
|-|-|
|**F**|F|
|**U**|U|
|**T**|T|

#### **NOT(A) - Negation**

|A|NOT(A)|
|-|-|
|**F**|T|
|**U**|U|
|**T**|F|

#### **AND(A, B) - Conjunction**

|A \ B|F|U|T|
|-|-|-|-|
|**F**|F|F|F|
|**U**|F|U|U|
|**T**|F|U|T|

#### **OR(A, B) - Disjunction**

|A \ B|F|U|T|
|-|-|-|-|
|**F**|F|U|T|
|**U**|U|U|T|
|**T**|T|T|T|

#### **XOR(A, B) - Exclusive Disjunction**

|A \ B|F|U|T|
|-|-|-|-|
|**F**|F|U|T|
|**U**|U|U|U|
|**T**|T|U|F|

#### **NAND(A, B) - Negated Conjunction**

|A \ B|F|U|T|
|-|-|-|-|
|**F**|T|T|T|
|**U**|T|U|U|
|**T**|T|U|F|

#### **NOR(A, B) - Negated Disjunction**

|A \ B|F|U|T|
|-|-|-|-|
|**F**|T|U|F|
|**U**|U|U|F|
|**T**|F|F|F|

#### **XNOR(A, B) - Negated Exclusive Disjunction**

|A \ B|F|U|T|
|-|-|-|-|
|**F**|T|U|F|
|**U**|U|U|U|
|**T**|F|U|T|

## Design

Library considers values **"0xAA - logic false"** and **"0x55 - logic true"** as fully defined. Any other values are considered to be **"unknown"** (indeterminate). There's a strong guarantee, that if any of the operands is indeterminate and the result of applied logic operation is "unknown", library will return defined value describing the **"unknown"** state, i.e. "0x00". In a sense, library is attempting to "normalize" the indeterminate values to at least some kind of deterministic and determinable state.

The _"safe"_ operations has an additional functionality to signal if any of the operands is/was undefined. This may be handy in situations, when logic operation by default overrides the "unknown" value and there's still a need to check correctness of all operands. These situations may happen when system consider only true/false states and all other states are invalid/erroneous (for example reading booleans from non-volatile memories, which may get corrupted).

**WARNING:** do not combine standard logic with three state logic! By definition **"0xAA - logic false"** will be always evaluated incorrectly.

```C
const tsb_boolean_t value = tsb_false_e;

if (value) // DO NOT USE THREE STATE LOGIC DIRECTLY!
{
    // this is probably what we do not want
    printf("This shall not be printed!\n");
}

if (value == tsb_false_e)
{
    // this is OK
    printf("Print this!\n");
}

if (TSB_IS_FALSE_fm(value))
{
    // this is also OK
    printf("Print this!\n");

    // other macros are provided as well
    //
    // TSB_IS_TRUE_fm()
    // TSB_IS_FALSE_fm()
    // TSB_IS_UNKNOWN_fm()
    // TSB_IS_NOT_TRUE_fm()
    // TSB_IS_NOT_FALSE_fm()
    // TSB_IS_NOT_UNKNOWN_fm()
    //
    // NOTE: theres a strong guarantee that result value of these macros are int 0/1; i.e. the standard logic values
}
```

## Dependencies

Library itself has **no external dependencies** - not even on standard library.

_Optionally:_ if you wish to run unit tests, you will need to install _cmocka_ unit testing framework (<https://cmocka.org/>).

## Installation

### Option (1) Copy-paste to your project

Library is intended to be used with embedded software, i.e. in very specialized environments. Simplest way to use the library in your project is to copy-paste content of ```src``` (i.e. files ```ThreeStateBool.c``` and ```ThreeStateBool.h```) directory into your own project (**NOTE: license restrictions still apply**). Since there are no external dependencies, the incorporation shall be very easy - just add it to your build system. In this case you can use your own compilation flags together with this library.

### Option (2) Build a library on your target system

The other way is to build locally the library. To do so, follow these instructions:

```Bash
# cd path/to/the/threestatebool
mkdir build  # (1) create build directory
cd build     # (2) change path to 
cmake ..     # (3) CMake configuration
make install # (4) install targets
make test    # (5) this is optional; requires cmocka unit testing library to be installed; see https://cmocka.org/
```

#### Changing installation prefix

The ```make install``` command will install **locally** following library artifacts:

```Bash
threestatebool/artifacts/include/ThreeStateBool.h
threestatebool/artifacts/lib/libThreeStateBool.a
```

The **local**  installation is chosen by default, since you may not have admin privileges on your system.

If you wish to install the library system-wide or into some custom location, you need to define appropriate macro during the CMake configuration:

```Bash
cmake .. -DINSTALL_PREFIX=/usr/local # (3) NOTE that "include" and "lib" directories will be created in the destination
```

#### Changing build type

By default, **Release** configuration is built (i.e. full optimization; no debug symbols). To change build type, defined appropriate macro during CMake configuration:

```Bash
cmake .. -DBUILD_TYPE=XXX # (3) where XXX is one of: Debug, Release, RelWithDebInfo or MinSizeRel

# For example
cmake .. -DINSTALL_PREFIX=/usr/local -DBUILD_TYPE=MinSizeRel
```

## Documentation

For library documentation see ```doc/*``` directory.

## Usage

```C
#include "ThreeStateBool.h"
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
    const tsb_boolean_t A1   = tsb_true_e;    // input bit A
    const tsb_boolean_t B1   = tsb_false_e;   // input bit B
    const tsb_boolean_t Cin1 = tsb_false_e;   // carry in bit
    tsb_boolean_t S          = tsb_unknown_e; // sum bit
    tsb_boolean_t Cout       = tsb_unknown_e; // carry out bit

    tsb_oneBitFullAdder_f(A1, B1, Cin1, &S, &Cout);

    const tsb_boolean_t A2   = tsb_true_e;                      // input bit A
    const tsb_boolean_t B2   = tsb_false_e;                     // input bit B
    const tsb_boolean_t Cin2 = tsb_unknown_e;                   // carry in bit
    tsb_error_t error        = TSB_BOTH_OPERANDS_KNOWN_MASK_cm; // error flags

    tsb_safeOneBitFullAdder_f(A2, B2, Cin2, &S, &Cout, &error);

    printf("S               = %s (%c)\n", tsb_toString_f(S), tsb_toChar_f(S));
    printf("Cout            = %s (%c)\n", tsb_toString_f(Cout), tsb_toChar_f(Cout));
    printf("Operand error   = %d\n", TSB_OPERAND_ERROR_fm(error));
    printf("Operand A error = %d\n", TSB_OPERAND_A_ERROR_fm(error));
    printf("Operand B error = %d\n", TSB_OPERAND_B_ERROR_fm(error));

    return 0;
}

```

## License

Project is distributed under **GNU GENERAL PUBLIC LICENSE Version 3** (GNU GPLv3). For more information see license file ```COPYING``` in the project root.
