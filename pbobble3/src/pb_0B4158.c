/* ROM 0x0B4158: probe neighboring grid slots via 0x0B1494 (order by 0x41F82B) to select a target slot and set direction flag 0x41F857. */
#include "pb_auto.h"

/* ROM 0x0B4CBE: compute grid slot pointer A1 = A4 + (((int8_t)D2 * W + (int8_t)D1) << 4), where W = rd8(0x41F828). */
static int sub_0B4CBE(const f3mem_t *m, f3regs_t *r)
{
    uint32_t d1 = set_word(r->d[1], (uint16_t)(int16_t)(int8_t)r->d[1]); /* 0x0B4CC2 ext.w d1 */
    uint32_t d2 = set_word(r->d[2], (uint16_t)(int16_t)(int8_t)r->d[2]); /* 0x0B4CC4 ext.w d2 */
    uint32_t d5_saved = r->d[5];
    uint16_t d5w = (uint16_t)rd8(m, 0x0041F828u);   /* 0x0B4CC6..0x0B4CC8 moveq #0,d5 ; move.b $41f828.l,d5 */

    r->a[7] -= 4u;                                  /* 0x0B4CBE movem.l d5,-(a7) */
    wr32(m, r->a[7], d5_saved);

    d2 = (uint32_t)(uint16_t)d2 * (uint32_t)d5w;    /* 0x0B4CCE mulu.w d5,d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 + (uint16_t)d1)); /* 0x0B4CD0 add.w d1,d2 */
    d2 = set_word(d2, (uint16_t)((uint16_t)d2 << 4));           /* 0x0B4CD2 lsl.w #4,d2 */
    r->a[1] = r->a[4] + (uint32_t)(int32_t)(int16_t)(uint16_t)d2; /* 0x0B4CD4..0x0B4CD6 movea.l a4,a1 ; adda.w d2,a1 */
    r->d[1] = d1;
    r->d[2] = d2;

    r->d[5] = rd32(m, r->a[7]);                     /* 0x0B4CD8 movem.l (a7)+,d5 */
    r->a[7] += 4u;
    r->a[7] += 4u;                                  /* 0x0B4CDC rts */
    return 0;
}

/* ROM 0x0B1494: look up neighbor direction D0 from slot A1; return neighbor cell in A2 and status byte in D1.b (0xFF if out of bounds). */
static int sub_0B1494(const f3mem_t *m, f3regs_t *r)
{
    uint32_t save_sp = r->a[7] - 12u;
    uint32_t a1 = r->a[1];
    uint32_t a2;
    uint16_t idx;
    uint8_t dx;
    uint8_t dy;
    uint8_t odd_parity;

    r->a[7] = save_sp;                              /* 0x0B1494 movem.l d0/d2/a1,-(a7) */
    wr32(m, save_sp + 0u, r->d[0]);
    wr32(m, save_sp + 4u, r->d[2]);
    wr32(m, save_sp + 8u, a1);

    odd_parity = (uint8_t)(((rd8(m, 0x0041F838u) >> 1) ^ rd8(m, a1 + 5u)) & 1u); /* 0x0B1498..0x0B14B2 */
    a2 = (odd_parity != 0u) ? 0x000B1500u : 0x000B150Cu; /* 0x0B14B4..0x0B14BC */

    idx = (uint16_t)(int16_t)(int8_t)r->d[0];       /* 0x0B14C2 ext.w d0 */
    r->d[0] = set_word(r->d[0], idx);
    dx = rd8(m, a2 + (uint32_t)(int32_t)(int16_t)(idx * 2));     /* 0x0B14C4 move.b (a2,d0.w*2),d1 */
    dy = rd8(m, a2 + 1u + (uint32_t)(int32_t)(int16_t)(idx * 2)); /* 0x0B14C8 move.b $1(a2,d0.w*2),d2 */
    dx = (uint8_t)(dx + rd8(m, a1 + 4u));           /* 0x0B14CC add.b $4(a1),d1 */
    dy = (uint8_t)(dy + rd8(m, a1 + 5u));           /* 0x0B14D0 add.b $5(a1),d2 */
    r->d[1] = (r->d[1] & 0xFFFFFF00u) | dx;
    r->d[2] = (r->d[2] & 0xFFFFFF00u) | dy;

    if (dy < 0x0Fu && (int8_t)dy >= 0 && (int8_t)dx >= 0 && dx < rd8(m, 0x0041F828u)) { /* 0x0B14D4..0x0B14E8 */
        push_long(m, r, 0x000B14EEu);               /* 0x0B14EA bsr.w $b4cbe */
        sub_0B4CBE(m, r);
        a2 = r->a[1];                               /* 0x0B14EE movea.l a1,a2 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | rd8(m, a2 + 2u); /* 0x0B14F0 move.b $2(a2),d1 */
    } else {
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | 0xFFu;  /* 0x0B14F6 move.b #$ff,d1 */
    }

    r->a[2] = a2;
    r->d[0] = rd32(m, save_sp + 0u);                /* 0x0B14FA movem.l (a7)+,d0/d2/a1 */
    r->d[2] = rd32(m, save_sp + 4u);
    r->a[1] = rd32(m, save_sp + 8u);
    r->a[7] = save_sp + 12u;
    r->a[7] += 4u;                                  /* 0x0B14FE rts */
    return 0;
}

/* partial 0x0B4302: store target slot A2 at 0x41F694 and update angle direction flag 0x41F857 from 0x41F82E/0x41F855. */
static int sub_0B4346(const f3mem_t *m, f3regs_t *r)
{
    uint8_t mode;
    uint8_t ang;
    uint8_t flag;

    /* 0x0B4346..0x0B434A btst.b #7,(a2) ; bne.b $b4346 (caller ensures bit 7 is clear) */
    if ((rd8(m, r->a[2]) & 0x80u) != 0u) {
        return -1;
    }
    wr32(m, 0x0041F694u, r->a[2]);                  /* 0x0B434C move.l a2,$41f694.l */

    mode = rd8(m, 0x0041F82Eu);                     /* 0x0B4352..0x0B4382 */
    ang = rd8(m, 0x0041F855u);
    switch (mode) {
    case 0u:
        flag = (ang < 0x2Au) ? 0u : 1u;             /* 0x0B4390..0x0B439A */
        break;
    case 1u:
        /* 0x0B439C..0x0B43BA: cmpi.b #0,$41f855; bcs (never) vs bcc (always) */
        flag = (rd8(m, 0x0041F82Bu) != 0u) ? 1u : 0u;
        break;
    case 2u:
        flag = (ang < 0xD6u) ? 0u : 1u;             /* 0x0B43BC..0x0B43C6 */
        break;
    case 3u:
        flag = (ang < 0xAAu) ? 0u : 1u;             /* 0x0B43C8..0x0B43D2 */
        break;
    case 4u:
        flag = (ang < 0x80u) ? 0u : 1u;             /* 0x0B43D4..0x0B43DC */
        break;
    default:
        flag = (ang < 0x56u) ? 0u : 1u;             /* 0x0B4384..0x0B438E */
        break;
    }
    wr8(m, 0x0041F857u, flag);                      /* 0x0B43DE..0x0B43EC */
    r->a[7] += 4u;                                  /* 0x0B43EE rts */
    return 0;
}

static int probe_dir(const f3mem_t *m, f3regs_t *r, uint8_t dir, uint32_t ret_pc)
{
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | dir;
    push_long(m, r, ret_pc);
    sub_0B1494(m, r);
    return (uint8_t)r->d[1] == 0u;
}

int Pb_0B4158(const f3mem_t *m, f3regs_t *r)
{
    if (rd8(m, 0x0041F82Bu) != 0u) {                /* 0x0B4158..0x0B415E tst.b $41f82b.l ; beq.b $b41a4 */
        if (probe_dir(m, r, 0u, 0x000B4168u)) goto done; /* 0x0B4160..0x0B416A */
        if (probe_dir(m, r, 2u, 0x000B4176u)) goto done; /* 0x0B416E..0x0B4178 */
        if (probe_dir(m, r, 5u, 0x000B4184u)) goto done; /* 0x0B417C..0x0B4186 */
        if (probe_dir(m, r, 3u, 0x000B4192u)) goto done; /* 0x0B418A..0x0B4194 */
        (void)probe_dir(m, r, 4u, 0x000B41A0u);          /* 0x0B4198..0x0B41A0 */
    } else {
        if (probe_dir(m, r, 2u, 0x000B41ACu)) goto done; /* 0x0B41A4..0x0B41AE */
        if (probe_dir(m, r, 0u, 0x000B41BAu)) goto done; /* 0x0B41B2..0x0B41BC */
        if (probe_dir(m, r, 3u, 0x000B41C8u)) goto done; /* 0x0B41C0..0x0B41CA */
        if (probe_dir(m, r, 5u, 0x000B41D6u)) goto done; /* 0x0B41CE..0x0B41D8 */
        (void)probe_dir(m, r, 4u, 0x000B41E4u);          /* 0x0B41DC..0x0B41E4 */
    }

done:
    return sub_0B4346(m, r);                        /* 0x0B41A0 / 0x0B41E4 / beq.w $b4346 */
}
