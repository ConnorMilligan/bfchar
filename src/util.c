#include "engine.h"

#include <string.h>
#include <stdlib.h>

int util_dice(char* roll) {
    int num_dice, die, sum, r;
    char *num_buff, *die_buff;
    char buff[16];

    // Toss anything that doesn't fit into our buffer or doesn't contain 'd'
    if (strlen(roll) > 16 || strchr(roll, 'd') == NULL)
        return -1;

    strcpy(buff, roll);
    num_buff = strtok(buff, "d");
    die_buff = strtok(NULL, "d");

    // Make sure tokens are tokening
    if (num_buff == NULL || die_buff == NULL)
        return -1;

    num_dice = atoi(num_buff);
    die = atoi(die_buff);

    // Also make sure we got no negatives
    if (num_dice < 1 && die < 1)
        return -1;
    
    //printf("roll %d of %d sided dice\n", num_dice, die);
    
    // Rolling time
    sum = 0;

    for (int i = 0; i < num_dice; i++) {
        r = (rand() % die) + 1;
        sum += r;
        //mvprintw(0+i, 20, "rolled %d, sum = %d\n", r, sum);
    }

    return sum;
}

// int main() {
//     printf("%d\n", util_dice("3d6"));
// }