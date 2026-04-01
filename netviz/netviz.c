#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IS_NUM(n) n >= '0' && n <= '9'

#define MAKE_SUBNETMASK(l) (0xffffffff << (32 - l))

#define GET_OCTET_PTR(ptr) ((uint8_t *)&ptr)

typedef uint32_t bits32;

typedef struct {
    bits32 address;

    bits32 mask;
    int8_t mask_nbits;

    bits32 bc_ip;
    bits32 first_ip;
    bits32 last_ip;

} ipNet;

void make_net(ipNet *res, bits32 address, bits32 mask_nbits) {
    res->address = address;

    res->mask = MAKE_SUBNETMASK(mask_nbits);
    res->mask_nbits = mask_nbits;

    res->address &= res->mask;

    res->bc_ip = res->address | (~res->mask);
    res->first_ip = res->address + 1;
    res->last_ip = res->bc_ip - 1;
}

void copy_net(const ipNet *src, ipNet *dest) {
    dest->address = src->address;

    dest->mask = src->mask;
    dest->mask_nbits = src->mask_nbits;

    dest->bc_ip = src->bc_ip;
    dest->first_ip = src->first_ip;
    dest->last_ip = src->last_ip;
}

void net_from_str(ipNet *res, const char *cidr) {
    bits32 address;
    uint8_t *addr_ptr = GET_OCTET_PTR(address);

    const char *p = cidr;
    char buf[4];
    for (int i = 3; i >= 0; i--) {

        const char *p_prev = p;
        while (IS_NUM(*p)) {
            p++;
        }
        int addresset_len = p - p_prev;
        memcpy(buf, p_prev, addresset_len);
        buf[addresset_len] = '\0';

        addr_ptr[i] = (int8_t)atoi(buf);
        p++;
    }

    assert(*(p - 1) == '/');

    int mask_nbits = atoi(p);
    make_net(res, address, mask_nbits);
}

#define PRINT_SUBNET_IMPL(FS, net_ptr)                                         \
    uint8_t *net_oct = GET_OCTET_PTR(net_ptr->address);                        \
    uint8_t *mask_oct = GET_OCTET_PTR(net_ptr->mask);                          \
    uint8_t *bc_oct = GET_OCTET_PTR(net_ptr->bc_ip);                           \
    uint8_t *first_oct = GET_OCTET_PTR(net_ptr->first_ip);                     \
    uint8_t *last_oct = GET_OCTET_PTR(net_ptr->last_ip);                       \
    printf("net address:  " FS "." FS "." FS "." FS " /%i\n"                   \
           "subnet mask:  " FS "." FS "." FS "." FS "\n"                       \
           "range:      " FS "." FS "." FS "." FS " - " FS "." FS "." FS       \
           "." FS "\n"                                                         \
           "broadcast ip: " FS "." FS "." FS "." FS "\n",                      \
           net_oct[3], net_oct[2], net_oct[1], net_oct[0],                     \
           net_ptr->mask_nbits, mask_oct[3], mask_oct[2], mask_oct[1],         \
           mask_oct[0], first_oct[3], first_oct[2], first_oct[1],              \
           first_oct[0], last_oct[3], last_oct[2], last_oct[1], last_oct[0],   \
           bc_oct[3], bc_oct[2], bc_oct[1], bc_oct[0]);                        \
    assert(__builtin_popcount(*(bits32 *)&net_ptr->mask) ==                    \
           net_ptr->mask_nbits);

void print_net(const ipNet *net) { PRINT_SUBNET_IMPL("%i", net) }

void print_net_bin(const ipNet *net) { PRINT_SUBNET_IMPL("%08b", net) }

int get_next_net(const ipNet *prev_net, ipNet *next_net) {
    copy_net(prev_net, next_net);

    // increment net address
    int offset = 32 - next_net->mask_nbits;
    next_net->address >>= offset;
    next_net->address++;
    next_net->address <<= offset;

    if (next_net->address == 0) {
        return 1; // No next net
    }

    // adjust net part addresses
    next_net->bc_ip = (next_net->address & next_net->mask) |
                      (next_net->bc_ip & (~next_net->mask));
    next_net->first_ip = (next_net->address & next_net->mask) |
                         (next_net->first_ip & (~next_net->mask));
    next_net->last_ip = (next_net->address & next_net->mask) |
                        (next_net->last_ip & (~next_net->mask));

    return 0;
}

void get_first_subnet(const ipNet *net, ipNet *subnet, int new_mask_nbits) {
    assert(net->mask_nbits <= new_mask_nbits);
    make_net(subnet, net->address, new_mask_nbits);
}

void print_subnets(const ipNet *net, int new_mask_nbits) {

    ipNet subnet;
    get_first_subnet(net, &subnet, new_mask_nbits);

    printf("Subnets:\n");
    int c = 0;
    do {

        print_net(&subnet);
        printf("\n\n");
    } while (!get_next_net(&subnet, &subnet) &&
             (subnet.address & net->mask) == net->address);
}

int main(int argc, const char **argv) {
    ipNet net;
    int new_nbits = 0;

    switch (argc) {
    case 2:
        net_from_str(&net, argv[1]);
        break;
    case 3:
        net_from_str(&net, argv[1]);
        new_nbits = atoi(argv[2]);
        break;
    default:
        printf("Usage:\n"
               "   subnets [xx.xx.xx.xx/yy]\n"
               "   subnets [xx.xx.xx.xx/yy] [subnets netbits ]\n");
        return 1;
    }

    printf("Network:\n");
    print_net(&net);

    if (new_nbits) {
        printf("\n\n");
        print_subnets(&net, new_nbits);
    }

    return 0;
}
