#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef enum { low, high } bit;

double get_percentage_high(const bit *bits, int count) {
    float chigh = 0;

    for (int i = 0; i < count; i++) {
        if (bits[i] == high) {
            chigh++;
        }
    }

    return chigh / count;
}

bit get_bit(double p_high /* probability that a high bit gets returned */) {

    if (rand() >= RAND_MAX * p_high) {
        return low;
    } else {
        return high;
    }
}

void debias(const bit *bits, int count, bit **new_bits, int *new_count) {
    /*
     * Take two bits
     * if they are the same throw them away
     * else throw only the first away
     *
     * given that:
     * low appears with probability of: p
     * high appears with probability of: (1 - p)
     *
     * p(01) == p(10)
     */

    *new_bits = malloc(count * sizeof(bits));
    *new_count = 0;

    for (int i = 0; i < (count / 2); i++) {

        bit b1 = bits[i];
        bit b2 = bits[i + 1];

        if (b1 != b2) {
            (*new_bits)[(*new_count)++] = b2;
        }
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        return 1;
    }

    int count = atoi(argv[1]);

    srand(time(NULL));

    bit *biased = malloc(count * sizeof(bit));

    for (int i = 0; i < count; i++) {
        biased[i] = get_bit(0.1);
    }

    printf("%lf percent of biased bits are 1\n",
           get_percentage_high(biased, count));

    bit *debiased;
    int deb_count;
    debias(biased, count, &debiased, &deb_count);

    printf("%lf percent of debiased bits are 1, %lf percent of bits lost\n",
           get_percentage_high(debiased, deb_count) * 100,
           (count - ((float)deb_count / count)) * 100);

    free(biased);
    free(debiased);

    return 0;
}
