#include "../includes/dlf.h"

const char *CheckKeyName(int key) {
    const char *touch_name = GetKeyName(key);
    if (touch_name == NULL) {
        switch(key) {
            case 263:
                return ("LEFT");
            case 262:
                return ("RIGHT");
                break;
            case 265:
                return ("UP");
                break;
            case 264:
                return ("DOWN");
                break;
            case 32:
                return ("SPACE");
                break;
            case 341:
                return ("LEFT CTRL");
                break;
            case 345:
                return ("RIGHT CTRL");
                break;
            case 340:
                return ("LEFT SHIFT");
                break;
            case 344:
                return ("RIGHT SHIFT");
                break;
            default:
                return ("undefined");
        }
    }
    else return (touch_name);
}