// check_proximity (gamecode/global.c, 148 bytes): 17 of 37 instructions differ, the order of the three `return -1;`

// OPEN: the original has three pieces of code for the results, in this order: -1 for both distances (line 233), 0 (235), and -1 for the height of the ball (238).
// Below, the last one comes first, and the compiler makes a conditional move (movz) of the other two. All registers are right.
// Tried, more than 130 versions: each of the three conditions as an early return, nested, with `else`, and turned round, in all combinations (112 of them, 15 at best); `goto` to a
// common `return -1;` (20); both distances first and one condition (29); a result variable (14); `while` instead of the first `if` (24).
// Best in numbers is `if (targetx > zone || (targety = abs(targety - sprite_ypos)) > zone)` behind the first early return (13): then only the place of the first `return -1;` is
// wrong. With `if (zball <= max_height) { ... } return -1;` around it the place is right and 20 instructions have other registers (v0 instead of a0 and a1): the compiler
// then forgets that the values belong to the parameters. Nobody calls the function.

/*
================
check_proximity

Whether the player whose turn it is stands near a place while the ball is low enough: 0 if so, -1 if not. Nobody calls it.
================
*/
short check_proximity(short targetx, short targety, short zone, short max_height)
{
    if (zball > max_height) {
        return -1;
    }

    targetx = abs(targetx - sprite_xpos);
    if (targetx > zone) {
        return -1;
    }

    targety = abs(targety - sprite_ypos);
    if (targety > zone) {
        return -1;
    }

    return 0;
}
