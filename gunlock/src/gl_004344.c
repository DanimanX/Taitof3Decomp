/* ROM 0x004344: restart eight tasks, allocating five from the low end and three from the high end. */
#include "gl_auto.h"

/* ROM 0x00162E: remove existing instances and allocate the first free task slot. */
static int restart_first(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));     /* 0x00162E */
    push_long(m, r, 0x001636u);                  /* 0x001632 */
    if (Gl_00152C(m, r) != 0)
        return -1;
    r->a[7] += 2u;                               /* 0x001636 */
    return Gl_001638(m, r);                      /* 0x001638 fall-through */
}

/* ROM 0x0016A0: remove existing instances and allocate the last free task slot. */
static int restart_last(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, rd16(m, r->a[7] + 4u));     /* 0x0016A0 */
    push_long(m, r, 0x0016A8u);                  /* 0x0016A4 */
    if (Gl_00152C(m, r) != 0)
        return -1;
    r->a[7] += 2u;                               /* 0x0016A8 */
    return Gl_0016AA(m, r);                      /* 0x0016AA fall-through */
}

int Gl_004344(const f3mem_t *m, f3regs_t *r)
{
    static const uint16_t first_ids[] = {5, 6, 9, 0xA, 0x13};
    static const uint16_t last_ids[] = {4, 8, 7};

    for (unsigned i = 0; i < sizeof(first_ids) / sizeof(first_ids[0]); ++i) {
        push_word(m, r, first_ids[i]);          /* 0x004344, 0x004350, 0x00435C, 0x004368, 0x004374 */
        push_long(m, r, 0x00434Eu + 12u * i);   /* 0x004348, 0x004354, 0x004360, 0x00436C, 0x004378 */
        if (restart_first(m, r) != 0)
            return -1;
        r->a[7] += 2u;                           /* 0x00434E, 0x00435A, 0x004366, 0x004372, 0x00437E */
    }
    for (unsigned i = 0; i < sizeof(last_ids) / sizeof(last_ids[0]); ++i) {
        push_word(m, r, last_ids[i]);           /* 0x004380, 0x00438C, 0x004398 */
        push_long(m, r, 0x00438Au + 12u * i);   /* 0x004384, 0x004390, 0x00439C */
        if (restart_last(m, r) != 0)
            return -1;
        r->a[7] += 2u;                           /* 0x00438A, 0x004396, 0x0043A2 */
    }
    r->a[7] += 4u;                               /* 0x0043A4 */
    return 0;
}
