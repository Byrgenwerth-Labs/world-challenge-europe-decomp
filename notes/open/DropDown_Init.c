// DropDown_Init (menus/menucont.c, 440 bytes): 25 of 110 instructions differ, only in the search through MenuOption_TextNumber[]

/*
OPEN: the loop over the items of the menu matches (with a second counter `Item`; with a pointer that is moved on, the loads differ). In the search the original works out the address of
MenuOption_TextNumber[i][1] as i * 4 + (table + 2), and the "+ 2" at run time inside the loop (0x10B85C), while the address of [i][0] and those at lines 1285 and 1288 have it the plain way.
Tried: for, while, do and endless loops, the search in the condition or in the body, [i][1], *(T[i] + 1), (*(T + i))[1], a pointer to the table, a table that is only declared in front of the
function. `if (...) { i++; } else { break; }` as the body is what copies the test in front of the loop, as the original has it.
*/
static short DropDown_Init(DROP_MENU_HEADER *DMHPtr)
{
    short i;
    short TextNumber;
    short MenuOpt;
    DROP_MENU_ITEM *DMIPtr;    // our name
    int Item;                  // our name

    if (MenuOption == 31) {
        MenuOpt = 32;
    } else {
        MenuOpt = MenuOption;
    }

    i = 0;
    while (MenuOption_TextNumber[i][0] != 0 || *(MenuOption_TextNumber[i] + 1) != 0) {
        if (*(MenuOption_TextNumber[i] + 1) != MenuOpt) {
            i++;
        } else {
            break;
        }
    }
    DMIPtr = DMHPtr->VoidPtr;
    if (MenuOption_TextNumber[i][1] != MenuOpt) {
        TextNumber = -1;
    } else {
        TextNumber = MenuOption_TextNumber[i][0];
    }

    Item = 0;
    do {
        if (DMIPtr[Item].Type == DDMI_ITEM_IMM || DMIPtr[Item].Type == DDMI_ITEM_LPTR) {
            if (CutDownDDMenus == 1) {
            if ((short) DMIPtr[Item].TextString == 0 || (short) DMIPtr[Item].TextString == 833 || (short) DMIPtr[Item].TextString == 834 || (short) DMIPtr[Item].TextString == 1050 || (short) DMIPtr[Item].TextString == 741 || (short) DMIPtr[Item].TextString == 762) {
                DMIPtr[Item].Status = DDMI_ACTIVE;
            } else {
                DMIPtr[Item].Status = DDMI_INACTIVE;
            }
            } else {
                DMIPtr[Item].Status = DDMI_ACTIVE;
            }
            if ((short) DMIPtr[Item].TextString == TextNumber) {
                DMIPtr[Item].Status = DDMI_INACTIVE;
            }
        }
        if ((short) DMIPtr[Item].TextString == 426) {
            if (DrLowruitsMessageLevelHouse == 0) {
                DMIPtr[Item].Status |= DDMI_TICKED;
            }
        }
        if ((short) DMIPtr[Item].TextString == 427) {
            if (DrLowruitsMessageLevelHouse == 1) {
                DMIPtr[Item].Status |= DDMI_TICKED;
            }
        }
        Item++;
    } while (DMIPtr[Item].Type != DDMI_END);

    return 8;
}
