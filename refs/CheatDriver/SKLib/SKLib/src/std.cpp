#include "std.h"

char cpp::isalnum(char ch)
{
    return
        (ch >= '0' && ch <= '9')
        || (ch >= 'A' && ch <= 'Z')
        || (ch >= 'a' && ch <= 'z')
        || ch == '_'
        || ch == '-'
        || ch == '.'
        ;
}

char cpp::isalnumcap(char ch) {
    return
        (ch >= '0' && ch <= '9')
        || (ch >= 'A' && ch <= 'Z');
}

bool cpp::isalnumstr(char* str) {
    // SEH-guarded: callers hand this pointers read out of driver-internal
    // structures (storport device extensions etc.) whose layout drifts
    // between Windows builds - a "valid page" check does NOT make a
    // valid string, an unbounded scan walks off the page end and the
    // unhandled AV bugchecks 0x1E mid-DriverEntry (crash-spoof-1.dmp)
    __try {
        int i = 0;
        while (str[i]) {
            if (!isalnum(str[i++]))
                return false;
        }
        return true;
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

bool cpp::isalnumstr_s(char* str, size_t max) {
    // same guard: strnlen_s still reads up to max bytes unguarded and
    // can cross a page boundary on a drifted pointer
    __try {
        int len = (int)strnlen_s(str, max);
        if (!len)
            return false;

        for (int i = 0; i < len; i++) {
            if (!isalnum(str[i]))
                return false;
        }
        return true;
    }
    __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}
