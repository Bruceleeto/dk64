#include <ultra64.h>
#include <stdarg.h>
#include "functions.h"

const char D_dk64_boot_80010310[] = "0123456789abcdefghijklmnopqrstuvwxyz";
const char D_dk64_boot_80010338[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
const char D_dk64_boot_80010360[] = "";
const char D_dk64_boot_80010364[] = "(null)";
const char D_dk64_boot_8001036C[] = "(nil)";

u8 *func_dk64_boot_80003120(u64 num, u8 *end, u32 base, s32 upper) {
    u8 *digits;
    u8 *p;

    if (upper) {
        digits = (u8 *)D_dk64_boot_80010338;
    } else {
        digits = (u8 *)D_dk64_boot_80010310;
    }
    p = end;
    while (num > 0) {
        p--;
        *p = digits[num % base];
        num /= base;
    }
    return p;
}

int _sprintf(char *str, const char *format, ...) {
    s32 ret;
    va_list args;
    va_start(args, format);

    ret = vsprintf(str, format, args);
    va_end(args);
    return ret;
}

#define outchar(x) do{ \
    done++;          \
    (*s++) = x;      \
} while(0)

#define PAD(x) \
    while(width > 0) { \
        width--;\
        outchar(x); \
    }

#define HAVE_LONGLONG 0

#define PTR void*

/* Cast the next arg, of type ARGTYPE, into CASTTYPE, and put it in VAR.  */
#define	castarg(var, argtype, casttype) \
 var = (casttype) va_arg(args, argtype)

/* Get the next arg, of type TYPE, and put it in VAR.  */
#define	nextarg(var, type)	castarg(var, type, type)

#define BUFSIZ 100

#define isdigit(c) ((c >= '0') && (c <= '9'))

// Returns the total number of characters written.
#ifndef TARGET_PC // the ports use their libc's (port_libc.h)
int vsprintf(u8* s, u8* format, va_list args) {
    /* Pointer into the format string.  */
    u8 *f;

    /* The string describing the size of groups of digits.  */
    u8 *grouping; 
    
    /* Number of u8acters written.  */
    int done = 0;

    f = format;
    while (*f != '\0') {
          /* Type modifiers.  */
          u8 is_short, is_long, is_long_double;

#ifdef	HAVE_LONGLONG
        /* We use the `L' modifier for `long long int'.  */
#define	is_longlong	is_long_double
#else
#define	is_longlong	0
#endif
        
        /* Format spec modifiers.  */
        u8 space, showsign, left, alt;
        
        /* Padding u8acter: ' ' or '0'.  */
        u8 pad;
        /* Width of a field.  */
        int width;

        /* Precision of a field.  */
        int prec;
        
        /* Decimal integer is negative.  */
        u8 is_neg;


        
        /* Current u8acter of the format.  */
        u8 fc;
        
        /* Base of a number to be written.  */
        int base;

        /* Integral values to be written.  */
        u64 num;
        s64 signed_num;
        
        /* String to be written.  */
        u8 *str;
        
        u8 work[BUFSIZ]; // sp17B

        s32 a1;
        s32 i;
        s32 unused2;
        s32 v1;
        s32 a0;
        s32 digit;

        if (*f != '%') {
	        /*   This isn't a format spec, so write everything out until the
	             next one.  To properly handle multibyte u8acters, we cannot
	             just search for a '%'.  Since multibyte u8acters are hairy
	             (and dealt with above), if we hit any byte above 127 (only
	             those can start a multibyte u8acter) we just punt back to
	             that code.  */
            while (*f != '%' && *f != '\0') {
	            outchar (*f++);
            }
            continue;
        }

        ++f;

        /* Check for "%%".  Note that although the ANSI standard lists
            '%' as a conversion specifier, it says "The complete format
            specification shall be `%%'," so we can avoid all the width
            and precision processing.  */
        if (*f == '%') {
            ++f;
            outchar('%');
            continue;
        }

        /* Check for spec modifiers.  */
        space = showsign = left = alt = 0;
        pad = ' ';
        while (*f == ' ' || *f == '+' || *f == '-' || *f == '#' || *f == '0') {
            switch (*f++) {
                case ' ':
                    /* Output a space in place of a sign, when there is no sign.  */
                    space = 1;
                    break;
                case '+':
                    /* Always output + or - for numbers.  */
                    showsign = 1;
                    break;
                case '-':
                    /* Left-justify things.  */
                    left = 1;
                    break;
                case '#':
                    /* Use the "alternate form":
                    Hex has 0x or 0X, FP always has a decimal point.  */
                    alt = 1;
                    break;
                case '0':
                    /* Pad with 0s.  */
                    pad = '0';
                    break;
            }
        }
        // end of while loop
        
        if (left) {
            pad = ' ';
        }

        /* Get the field width.  */
        width = 0;
        if (*f == '*') {
            /* The field width is given in an argument.
               A negative field width indicates left justification.  */
            nextarg(width, int);
            if (width < 0) {
                width = -width;
                left = 1;
            }
            ++f;
        } else {
            while (isdigit(*f)) {
                width *= 10;
                width += *f++ - '0';
            }
        }

        /* Get the precision.  */
        /* -1 means none given; 0 means explicit 0.  */
        prec = -1;
        if (*f == '.') {
            ++f;
            if (*f == '*') {
                /* The precision is given in an argument.  */
                nextarg(prec, int);
                /* Avoid idiocy.  */
                if (prec < 0) {
                    prec = -1;
                }
                ++f;
            } else if (isdigit (*f)) {
                prec = 0;
                while (isdigit(*f)) {
                    prec *= 10;
                    prec += *f++ - '0';
                }
            }
        }

        /* Check for type modifiers.  */
        is_short = is_long = is_long_double = 0;
        while (*f == 'h' || *f == 'l' || *f == 'L' || *f == 'Z' || *f == 'q') {
            switch (*f++) {
                case 'h':
                    /* int's are short int's.  */
                    is_short = 1;
                    break;
                case 'l':
#ifdef	HAVE_LONGLONG
                    if (is_long) {
                        /* A double `l' is equivalent to an `L'.  */
                        is_longlong = 1;
                    } else {
#endif
                    /* int's are long int's.  */
                        is_long = 1;
                    }
                    break;
                case 'L':
                    /* double's are long double's, and int's are long long int's.  */
                    is_long_double = 1;
                    break;
                case 'Z':
                    /* int's are size_t's.  */
#ifdef	HAVE_LONGLONG
                    //assert (sizeof(size_t) <= sizeof(unsigned long long int));
                    //is_longlong = sizeof(size_t) > sizeof(unsigned long int);
#endif
                    is_long = TRUE; //sizeof(size_t) > sizeof(unsigned int);
                    break;
                case 'q':
                    is_longlong = 1;
                    break;
            }
        }

        /* Format specification.  */
        fc = *f++;
        switch (fc) {
            case 'i':
            case 'd':
                /* Decimal integer.  */
                base = 10;
                if (is_longlong) {
                    nextarg(signed_num, s64);
                } else if (is_long) {
                    nextarg(signed_num, long int);
                } else if (!is_short) {
                    castarg(signed_num, int, long int);
                } else {
                    castarg(signed_num, int, short int);
                }
                    
                is_neg = signed_num < 0;
                num = is_neg ? (- signed_num) : signed_num;
                goto number;
            case 'u':
                /* Decimal unsigned integer.  */
                base = 10;
                goto unsigned_number;
            case 'o':
                /* Octal unsigned integer.  */
                base = 8;
                goto unsigned_number;
            case 'X':
                /* Hexadecimal unsigned integer.  */
                base = 16;
                // goto unsigned_number; // this is not commented out in diddy kong racing
            case 'x':
                /* Hex with lower-case digits.  */
                base = 16;

            unsigned_number:
                /* Unsigned number of base BASE.  */
                if (is_longlong) {
                    castarg(num, s64, u64);
                } else if (is_long) {
                    castarg(num, long int, unsigned long int);
                } else if (!is_short) {
	                castarg(num, int, unsigned int);
                } else {
	                castarg(num, int, unsigned short int);
                }
                /* ANSI only specifies the `+' and
                   ` ' flags for signed conversions.  */
                is_neg = showsign = space = 0;

            number:
                /* Number of base BASE.  */
                {
	                u8 *w;
	                u8 *workend = &work[sizeof(work) - 1]; // spF8

                    //if (D_800E2EF0) {
                    //    outchar(0x84);
                    //}
                    if (prec >= 0) {
                        pad = ' ';
                    }
	                  /* Supply a default precision if none was given.  */
	                if (prec == -1) {
		                prec = 1;
                    }

	                /* Put the number in WORK.  */
	                w = func_dk64_boot_80003120(num, workend + 1, base, fc == 'X') - 1;
	                width -= workend - w;
	                prec -= workend - w;

	                if (alt && base == 8 && prec <= 0) {
		                *w-- = '0';
		                width--;
		            }

	                if (prec > 0) {
		                width -= prec;
		                while (prec-- > 0) {
		                    *w-- = '0';
                        }
		            }

	                if (alt && base == 16) {
		                width -= 2;
                    }

	                if (is_neg || showsign || space) {
		                width--;
                    }

	                if (!left && pad == ' ') {
		                while (width-- > 0) {
		                    outchar(' ');
                        }
                    }
                    
	                if (is_neg) {
		                outchar('-');
                    } else if (showsign) {
		                outchar('+');
                    } else if (space) {
		                outchar(' ');
                    }

	                if (alt && base == 16) {
		                outchar('0');
		                outchar(fc);
		            }

	                if (!left && pad == '0') {
		                while (width-- > 0) {
		                    outchar('0');
                        }
                    }

	                /* Write the number.  */
	                while (++w <= workend) {
		                outchar(*w);
                    }

	                if (left) {
	                    while (width-- > 0) {
		                    outchar(' ');
                        }
                    }
	            }
	            break;

	        case 'e':
	        case 'E':
	        {
                s32 showDash; // a1 in this scope
                s32 a05;
                f64 f02;
                f64 f16;
                f64 f0;
                f64 spD0;
                s32 pad2;
                s32 s4; // spC8

                showDash = FALSE;
                //if (D_800E2EF0) {
                //     outchar(0x84);
                //}

                if (prec < 0) {
                    prec = 6;
                }

                if (is_short) {
                    castarg(spD0, f32, f64);
                } else {
                    nextarg(spD0, f64);
                }

                if (*((s8*)&spD0) < 0) {
                    showDash = TRUE;
                    spD0 = -spD0;
                }

                if (spD0 == 0.0) {
                    s4 = 0;
                    f16 = 1.0;
                } else if (spD0 < 1.0){
                    s4 = 0;
                    f16 = 1.0;
                    while (spD0 < f16) {
                        f16 /= 10.0;
                        s4--;
                    }
                }

                if (spD0 >= 1.0) {
                    s4 = 0;
                    f16 = 1.0;
                    f0 = 10.0;
                    
                    while (f0 <= spD0) {
                        f16 = f0;
                        f0 *= 10.0;
                        s4++;
                    }
                }

                f02 = f16 * 0.5;
                
                for (digit = prec; digit > 0; digit--) {
                    f02 /= 10.0;
                }

                
                spD0 += f02;
                f02 = f16 * 10.0;
                if (spD0 >= f02) {
                    f16 = f02;
                    s4++;
                }

                a1 = (showDash || showsign || space) + prec + (prec > 0 || alt) + (s4 >= 100) + 5 ;

                if (!left && pad == ' ') {
                    while (width-- > a1) {
                        outchar(pad);
                    }
                }

                if (showDash) {
                    outchar('-');
                } else if (showsign) {
                    outchar('+');
                } else if (space) {
                    outchar(' ');
                }

                if (!left && pad == '0') {
                    while (width-- > a1) {
                        outchar(pad);
                    }
                }

                digit = '0';
                while (spD0 >= f16) {
                    spD0 -= f16;
                    digit++;
                }
                outchar(digit);
                f16 /= 10.0;

                if (prec > 0 || alt) {
                    outchar('.');
                }

                while (prec > 0) {
                    digit = '0';
                    while (spD0 >= f16) {
                        spD0 -= f16;
                        digit++;
                    }
                    outchar(digit);
                    f16 /= 10.0;
                    prec--;
                }

                outchar(fc);

                if (s4 < 0) { \
                    s4 = -s4; \
                    outchar('-'); \
                } else { \
                    outchar('+');
                }

                if (s4 >= 100) {
                    outchar('0' + (s4 / 100));
                }

                outchar('0' + ((s4 / 10) % 10));
                outchar('0' + (s4 % 10));
                
                if (left) {
                    while (width-- > a1) {
                        outchar(' ');
                    }
                }
                break;
            }
            case 'G':
            case 'g':
                break;
            case 'f':
            {
                f64 f12 = 1.0;
                f64 f14;
                f64 f2;
                s32 pad_spE4;
                s32 showDash;
                s32 a05;
                s32 i;
                f64 spD0;

                showDash = FALSE;
                
                //if (D_800E2EF0) {
                //     outchar(0x84);
                //}
                if (prec < 0) {
                    prec = 6;
                }
                
                for (digit = 0; digit < prec; digit++) {
		            f12 /= 10.0;
                }

                if (is_short) {
                    castarg(spD0, f32, f64);
                } else {
                    nextarg(spD0, f64);
                }

                if (spD0 < 0.0) {
                    showDash = TRUE;
                    spD0 = -spD0;
                }

                spD0 += f12 * 0.5;

                digit = 1;
                f2 = 1.0;
                f14 = 10.0;
                while (spD0 >= f14) {
                    f2 = f14;
                    f14 *= 10.0;
                    digit++;
                }

                pad_spE4 = (showDash || showsign || space) + (prec > 0 || alt) + digit + prec;
                
                if (!left && pad == ' ') {
                    while (width-- > pad_spE4) {
                        outchar(pad);
                    }
                }
                
                if (showDash) {
                    outchar('-');
                } else if (showsign) {
                    outchar('+');
                } else if (space) {
                    outchar(' ');
                }

                if (!left && pad == '0') {
                    while (width-- > pad_spE4) { outchar(pad); }
                }
                
                do {
                    digit = '0';
                    while (spD0 >= f2) {
                        spD0 -= f2;
                        digit++;
                    }
                    f2 /= 10.0;
                    outchar(digit);
                } while (f2 >= 1.0);

                if (prec > 0 || alt) {
                    outchar('.');
                }

                while (prec > 0) {
                    digit = '0';
                    while (spD0 >= f2) {
                        spD0 -= f2;
                        digit++;
                    }
                    outchar(digit);
                    f2 /= 10.0;
                    prec--;
                }

                if (left) {
                    while (pad_spE4 < width--) {outchar(' ');}
                }
                break;
            }
	        case 'c':
	            /* Character.  */
	            nextarg(num, int);
	            if (!left) {
	                while (--width > 0) {
	                    outchar(pad);
                    }
                }
	            outchar((u8) num);
	            if (left) {
	                while (--width > 0) {
	                    outchar(' ');
                    }
                }
	            break;

	        case 's':
	        {
                u32 len; // in diddy kong racing this is s32

	            nextarg(str, u8 *);
	            if (str == NULL) {
		            /* Write "(null)" if there's space.  */
		            if (prec == -1 || prec >= (int) sizeof(D_dk64_boot_80010364) - 1) {
		                str = D_dk64_boot_80010364;
		                len = sizeof(D_dk64_boot_80010364) - 1;
		            } else {
		                str = D_dk64_boot_80010360;
		                len = 0;
		            }
                } else {
		            len = strlen(str);
                }

	            if (prec != -1 && prec < len) {
		            len = prec;
                }
	            width -= len;

	            if (!left) {
		            while (width-- > 0) {
                        outchar(' ');
                    }
                } // problem here
                while (len-- > 0) {
                    outchar(*str++);
                }
                    
	            if (left) {
		            while (width-- > 0) {
                        outchar(' ');
                    }
                }
	        }
	        break;

	        case 'p':
	            /* Generic pointer.  */
	        {
	            PTR ptr;
	            nextarg(ptr, PTR);
	            if (ptr != NULL) {
		            /* If the pointer is not NULL, write it as a %#x spec.  */
		            base = 16;
		            fc = 'x';
		            alt = 1;
		            num = (unsigned long int) ptr;
		            is_neg = 0;
		            goto number;
    		    } else {
    		        /* Write "(nil)" for a nil pointer.  */
    		        u8 *p;
    
    		        width -= sizeof (D_dk64_boot_8001036C) - 1;
    		        if (!left) {
        		        while (width-- > 0) {
        		            outchar(' ');
                        }
                    }
                    grouping = D_dk64_boot_8001036C;
    		        while (*grouping != '\0') {
    		            outchar(*grouping++);
                    }
    		        if (left) {
    		            while (width-- > 0) {
    		                outchar(' ');
                        }
                    }
    		    }
    	    }
    	    break;

	        case 'n':
	            /* Answer the count of u8acters written.  */
	            if (is_longlong) {
	                s64 *p;
	                nextarg(p, s64 *);
		            *p = done;
	            } else if (is_long) {
	                long int *p;
	                nextarg(p, long int *);
	                *p = done;
                } else if (!is_short) {
	                int *p;
	                nextarg(p, int *);
	                *p = done;
	            } else {
	                short int *p;
	                nextarg(p, short int *);
		            *p = done;
	            }
	            break;
	        default:
	            /* Unrecognized format specifier.  */
	            break;
	    }
        //if (D_800E2EF0) {
        //    outchar(0x83);
        //} 
    }
    *s = '\0';
    return done;
}
#endif