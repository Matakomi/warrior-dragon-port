// Header file to be included by modules using MISCMATH


#ifndef MISCMATH_EXTERN_AlreadyDefined
#define MISCMATH_EXTERN_AlreadyDefined


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// EXTERNAL INCLUDES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#include "..\cle\extern.h"



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// DEFINITIONS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// FUNCTION PROTOTYPES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

uint8 TOPLEVEL MiscMath_BSFB (
        uint8 SearchMe          // This is the byte to search forward
        );

uint8 TOPLEVEL MiscMath_BSFW (
        uint16 SearchMe         // This is the word to search forward
        );

uint8 TOPLEVEL MiscMath_BSFD (
        uint32 SearchMe         // This is the double word to search forward
        );

uint8 TOPLEVEL MiscMath_BSRB (
        uint8 SearchMe          // This is the byte to search backward
        );

uint8 TOPLEVEL MiscMath_BSRW (
        uint16 SearchMe         // This is the word to search backward
        );

uint8 TOPLEVEL MiscMath_BSRD (
        uint32 SearchMe         // This is the double word to search backward
        );

uint8 TOPLEVEL MiscMath_SignedShiftB (
        uint8 ShiftMe,              // This is the byte to shift
        sint8 AmountToShift         // This is the amount to shift
        );
uint16 TOPLEVEL MiscMath_SignedShiftW (
        uint16 ShiftMe,             // This is the word to shift
        sint8 AmountToShift         // This is the amount to shift
        );
uint32 TOPLEVEL MiscMath_SignedShiftD (
        uint32 ShiftMe,             // This is the double word to shift
        sint8 AmountToShift         // This is the amount to shift
        );
uint8 TOPLEVEL MiscMath_SignedRotateB (
        uint8 RotateMe,             // This is the byte to rotate
        sint8 AmountToRotate        // This is the amount to rotate
        );
uint16 TOPLEVEL MiscMath_SignedRotateW (
        uint16 RotateMe,            // This is the word to rotate
        sint8 AmountToRotate        // This is the amount to rotate
        );
uint32 TOPLEVEL MiscMath_SignedRotateD (
        uint32 RotateMe,            // This is the double word to rotate
        sint8 AmountToRotate        // This is the amount to rotate
        );

uint32 TOPLEVEL MiscMath_SquareRoot32 (
        uint32 Square   // The number whose square root is desired:  32.0 bits
        );

uint32 TOPLEVEL MiscMath_SquareRoot1616 (
        uint32 Square   // The number whose square root is desired: 16.16 bits
        );

uint64 TOPLEVEL MiscMath_SquareRoot4816 (
        uint64 Square   // The square whose square root is desired:  48.16 bits
        );

uint64 TOPLEVEL MiscMath_SquareRoot4816Fast (
        uint64 Square   // The square whose square root is desired:  48.16 bits
        );




void TOPLEVEL MiscMath_Initialize ( void );


#endif
