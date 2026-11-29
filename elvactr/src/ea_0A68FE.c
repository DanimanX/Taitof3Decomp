/* ROM 0x0A68FE: pop one record from the free list head at A5-0x0AE8 (0x407518)
 * - take *(head), bump the head by 4, clear that long and re-zero the record:
 * words +0x0/+0x4/+0x8/+0xC/+0x10, +0x12 = 0xFF, +0x13 = 0 - and store the
 * record in A4+0x4. When the head has reached the 0x407518 end marker return
 * D0 = 0 instead.
 *
 *   0A68FE  a0 = *(A5-0xAE8) ; cmpa.l #0x407518,a0 ; bcc 0x0A6936
 *   0A690A  a1 = (a0) ; d0 = a1 ; clr.l (a0)+ ; *(A5-0xAE8) = a0
 *   0A6914  A4+4 = a1 ; clear the record's words, +0x12 = 0xFF, +0x13 = 0
 *   0A6936  moveq #0,d0 (empty) ; 0x0A6938 rts
 */
#include "ea_auto.h"

int Ea_0A68FE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a4 = r->a[4], a5 = r->a[5];
    uint32_t a0 = rd32(m, a5 - 0x0AE8u);           /* 0x0A68FE movea.l -$ae8(a5),a0 */
    uint32_t a1;

    if (a0 >= 0x00407518u) {                        /* 0x0A6902/0x0A6908 bcc */
        r->d[0] = 0u;                               /* 0x0A6936 moveq #0,d0 */
        r->a[7] += 4u;                              /* 0x0A6938 rts */
        return 0;
    }

    a1 = rd32(m, a0);                               /* 0x0A690A movea.l (a0),a1 */
    r->d[0] = a1;                                   /* 0x0A690C move.l a1,d0 */
    wr32(m, a0, 0u);                                /* 0x0A690E clr.l (a0)+ */
    a0 += 4u;
    wr32(m, a5 - 0x0AE8u, a0);                      /* 0x0A6910 move.l a0,-$ae8(a5) */
    r->a[0] = a0;

    wr32(m, a4 + 0x0004u, a1);                      /* 0x0A6914 move.l a1,$4(a4) */
    wr16(m, a1 + 0x0000u, 0u);                      /* 0x0A6918 */
    wr16(m, a1 + 0x0008u, 0u);                      /* 0x0A691A */
    wr16(m, a1 + 0x0004u, 0u);                      /* 0x0A691E */
    wr16(m, a1 + 0x000Cu, 0u);                      /* 0x0A6922 */
    wr16(m, a1 + 0x0010u, 0u);                      /* 0x0A6926 */
    wr8(m, a1 + 0x0012u, 0xFFu);                    /* 0x0A692A move.b #$ff,$12(a1) */
    wr8(m, a1 + 0x0013u, 0x00u);                    /* 0x0A6930 clr.b $13(a1) */
    r->a[1] = a1;
    r->a[7] += 4u;                                  /* 0x0A6938 rts */
    return 0;
}
