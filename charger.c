#include <stdio.h>

#define START_MV      3000   /* empty cell                          */
#define CV_START_MV   3700   /* from here the charge slows down     */
#define FULL_MV       4200   /* charging stops here                 */
#define STEP_CC_MV      50   /* mV per minute below CV_START_MV     */
#define STEP_CV_MV      20   /* mV per minute from CV_START_MV      */
#define PRINT_EVERY_MIN 10   /* print one line every 10 minutes     */

/* Same thresholds as cell.c */
static const char *cell_state(int mv)
{
    if (mv < 3000 || mv > 4200) {
        return "INVALID";
    } else if (mv < 3300) {
        return "LOW";
    } else if (mv < 3700) {
        return "OK";
    } else if (mv < 4100) {
        return "GOOD";
    } else {
        return "FULL";
    }
}

/* 3000 mV = 0 %, 4200 mV = 100 % (1200 mV / 100 = 12 mV per percent) */
static int state_of_charge(int mv)
{
    return (mv - START_MV) / 12;
}

int main(void)
{
    int cell_mv = START_MV;
    int minutes = 0;

    while (cell_mv < FULL_MV) {               /* < : at 4200 charging stops */
        if (minutes % PRINT_EVERY_MIN == 0) {
            printf("min %3d  %4d mV  %3d %%  %s\n",
                   minutes, cell_mv, state_of_charge(cell_mv), cell_state(cell_mv));
        }

        if (cell_mv < CV_START_MV) {          /* the step depends only on the voltage */
            cell_mv += STEP_CC_MV;
        } else {
            cell_mv += STEP_CV_MV;
        }
        minutes++;                            /* one loop turn = one minute */
    }

    /* final line, at 4200 mV */
    printf("min %3d  %4d mV  %3d %%  %s\n",
           minutes, cell_mv, state_of_charge(cell_mv), cell_state(cell_mv));
    printf("Fully charged. Total time: %d minutes\n", minutes);

    return 0;
}
