// Language extensions


// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// COMPILE DIRECTIVES
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА



// ллл OS TYPE ллл

#define MACOS	0		// Macintosh operating system
#define WIN32OS 1		// Windows 95/98/NT for PC
#define WIN16OS 2		// Windows 3.1 for PC

#define TARGET_OS WIN32OS	// Target OS



// ллл ENDIAN ллл

#define LITTLE	0
#define BIG	1

#define ENDIAN LITTLE		// can be BIG or LITTLE



// ллл CPU TYPE ллл

#define OTHER	    0
#define INTEL386    1		// Intel 80386 or compatible

#define CPU OTHER	     // can be OTHER or INTEL386



// ллл TOP LEVEL CALL TYPE ллл

#define TOPLEVEL __stdcall




// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// COMMON TYPEDEFS
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

typedef unsigned char	    uint8;
typedef unsigned short int  uint16;
typedef unsigned long int   uint32;
typedef signed char	    sint8;
typedef signed short int    sint16;
typedef signed long int     sint32;

#if TARGET_OS == WIN32OS

    typedef unsigned __int64	uint64;
    typedef signed __int64	sint64;

#endif

#if TARGET_OS == MACOS

    typedef unsigned long long	uint64;

#endif

#define FALSE	0
#define TRUE	1



// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
//
// LANGUAGE EXTENSION
// ллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА
// лллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллллВБА

#define ABSVALUE( x ) (((x) > 0) ? (x) : (-(x)))

#define g(a, b) a ## b

#define A2D( Name, SizeY, x, y )			    \
	Name [ x * g(SizeY, .Size) + y ]

#define A3D( Name, SizeY, SizeZ, x, y, z )		    \
	Name [ (( (x) * g(SizeY, .Size) + (y)) * g(SizeZ, .Size) + (z)	]

#define shrr( value, bits )				    \
	((value >> (bits-1)) + 1) >> 1

#define ZeroData( object )				    \
	memset ( &object, 0, sizeof ( object ) )

#define ZeroDataPtr( object )				       \
	memset ( object, 0, sizeof ( *object ) )


// ллл Endian switch:  From little to current, or from current to little ллл

#if ENDIAN == LITTLE

    #define LEND_UINT16(x)  (x)

#else

    #define LEND_UINT16(x) (uint16) (	      \
	(((uint16)x) << 8) |		      \
	(((uint16)x) >> 8)		      \
	)

#endif


#if ENDIAN == LITTLE

    #define LEND_UINT32(x)  (x)

#else

    #define LEND_UINT32(x) (uint32) (		  \
	((((uint32)x) << 24 )) |		  \
	((((uint32)x) >> 24 )) |		  \
	((((uint32)x) >> 8 ) & 0xFF00 ) |	  \
	((((uint32)x) << 8 ) & 0xFF0000 )	  \
	)

#endif


// ллл Endian switch:  From big to current, or from current to big ллл

#if ENDIAN == BIG

    #define BEND_UINT16(x)  (x)

#else

    #define BEND_UINT16(x) (uint16) (	      \
	(((uint16)x) << 8) |		      \
	(((uint16)x) >> 8)		      \
	)

#endif

#if ENDIAN == BIG

    #define BEND_UINT32(x)  (x)

#else

    #define BEND_UINT32(x) (uint32) (		  \
	((((uint32)x) << 24 )) |		  \
	((((uint32)x) >> 24 )) |		  \
	((((uint32)x) >> 8 ) & 0xFF00 ) |	  \
	((((uint32)x) << 8 ) & 0xFF0000 )	  \
	)

#endif


#ifdef NDEBUG
    #define BreakIf(x) ;
#else
    #define BreakIf(x) if (x) { _asm { int 3 }}
#endif

#ifdef NDEBUG
    #define Report(x,y) ;
#else
    #define Report(x,y) CLE_Report ( x, y );
#endif

#ifdef NDEBUG
    #define ReportIf(c,x,y) ;
#else
    #define ReportIf(c,x,y) if (c) { CLE_Report ( x, y ); }
#endif

#ifdef NDEBUG
    #define BreakReportIf(c,x,y) ;
#else
    #define BreakReportIf(c,x,y) if (c) { CLE_Report ( x, y ); _asm { int 3 }}
#endif



