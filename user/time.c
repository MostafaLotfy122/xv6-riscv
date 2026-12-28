#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

int main() {
    struct rtcdate rtc; //Declares a struct rtcdate variable

    if(gettime(&rtc) == 0) {//Calls gettime()
        printf("Current date and time:\n");
        printf("Date: %d-%d-%d\n", rtc.year, rtc.month, rtc.day);
        printf("Time: %d:%d:%d\n", rtc.hour, rtc.minute, rtc.second);
    } else {
        printf("Failed to get time\n");
    }

    exit(0);
}
