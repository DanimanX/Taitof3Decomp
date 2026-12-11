/* ROM 0x03257E: build a sprite strip into sprite RAM at A0 from a ROM layout
 * block: D4 selects the 64-word coordinate table chunk (0x35050), D6 the byte
 * stream (0x34F50), D2/D3 bias the two coordinates, A1 the stream. The first
 * long of the stream gives A4 (the layout block) and its top two bits select
 * one of four 0x32748 draw handlers; 0x32758 then dispatches on the block's
 * type byte through the 0x3287E table. */
#include "gl_auto.h"

/* one 8-byte sprite cell: tile word first, then the coordinate word */
#define SPR_TILE(v) do { r->a[0] -= 8u; wr16(m, r->a[0], (uint16_t)(v)); } while (0)
#define SPR_DATA()  do { r->a[0] -= 8u; r->a[4] -= 2u;                     \
                         wr16(m, r->a[0], rd16(m, r->a[4])); } while (0)
#define SPR_TAIL(d1v, d4v) do {                                            \
        r->a[0] -= 8u;                                                      \
        r->d[5] = (r->d[5] & 0xFFFF0000u) |                                \
                  (uint16_t)((uint16_t)r->d[5] | 0x0800u);                 \
        wr16(m, r->a[0], (uint16_t)r->d[5]);                               \
        r->a[0] -= 4u; wr32(m, r->a[0], (d1v));                            \
        r->a[0] -= 2u; wr16(m, r->a[0], (uint16_t)(d4v));                  \
        r->a[0] -= 2u; r->a[4] -= 2u; wr16(m, r->a[0], rd16(m, r->a[4]));  \
    } while (0)

/* 0x032F26: 13-cell strip (table index 12). Pairs of tile + data words. */
static void d_32F26(const f3mem_t *m, f3regs_t *r)
{
    SPR_TILE(0x7400u); SPR_DATA();
    SPR_TILE(0x7C00u); SPR_DATA();
    SPR_TILE(0xCC00u); SPR_DATA();
    SPR_TILE(0x7C00u); SPR_DATA();
    SPR_TILE(0x7C00u); SPR_DATA();
    SPR_TILE(0xCC00u); SPR_DATA();
    SPR_TILE(0x7C00u); SPR_DATA();
    SPR_TILE(0x7C00u); SPR_DATA();
    SPR_TAIL(r->d[1], r->d[4]);
}

/* 0x033088: strip variant (table index 11): 5 cells. */
static void d_33088(const f3mem_t *m, f3regs_t *r)
{
    SPR_TILE(0x7400u); SPR_DATA();
    SPR_TILE(0x7C00u); SPR_DATA();
    SPR_TILE(0xCC00u); SPR_DATA();
    SPR_TILE(0x7C00u); SPR_DATA();
    SPR_TILE(0x7C00u); SPR_DATA();
    SPR_TAIL(r->d[1], r->d[4]);
}

/* 0x0330CA: strip variant (table index 6): 3 cells. */
static void d_330CA(const f3mem_t *m, f3regs_t *r)
{
    SPR_TILE(0x7400u); SPR_DATA();
    SPR_TILE(0xCC00u); SPR_DATA();
    SPR_TILE(0x7C00u); SPR_DATA();
    SPR_TAIL(r->d[1], r->d[4]);
}

int Gl_03257E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    uint32_t a2, a4;
    uint32_t d6;
    uint16_t w;
    uint8_t type;

    /* 0x03257E moveq #$0,d0 ; 0x032580 move.b d4,d0 */
    r->d[0] = (r->d[0] & 0xFFFFFF00u) | (r->d[4] & 0xFFu);
    /* 0x032582 lsl.w #$8,d4 ; 0x032584 move.b d0,d4 ; 0x032586 lsl.w #$6,d0 */
    r->d[4] = (r->d[4] & 0xFFFF0000u) |
              (uint16_t)((((uint16_t)r->d[4] << 8) & 0xFF00u) | (r->d[0] & 0xFFu));
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] << 6);

    /* 0x032588 lea.l $2ac6(a16,d0.w),a2 : base 0x35050 */
    a2 = 0x00035050u + (uint32_t)(uint16_t)r->d[0];
    r->a[2] = a2;
    /* 0x03258E adda.w $29c0(a16,d6.w*2),a1 : word at 0x34F50 + 2*d6.w */
    w = rd16(m, 0x00034F50u + 2u * (uint32_t)(uint16_t)r->d[6]);
    r->a[1] += (uint32_t)(int32_t)(int16_t)w;

    /* 0x032596..0x0325A8: first coordinate */
    r->d[1] = (r->d[1] & 0xFFFF0000u) | rd8(m, r->a[1]);
    r->a[1] += 1u;
    {
        int16_t i = (int16_t)(int8_t)(uint8_t)r->d[1];
        if (i < 0) {
            w = rd16(m, a2 + 2u * (uint32_t)(uint16_t)(uint16_t)(-i));
            w = (uint16_t)(0u - w);
        } else {
            w = rd16(m, a2 + 2u * (uint32_t)(uint16_t)i);
        }
    }
    r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(w + (uint16_t)r->d[3]); /* 0x0325AA */
    r->d[1] = (r->d[1] << 16) | (r->d[1] >> 16);                           /* 0x0325AC swap d1 */

    /* 0x0325AE..0x0325C2: second coordinate (byte into D1.b, then table) */
    {
        uint8_t byte = rd8(m, r->a[1]);
        int16_t i;
        r->a[1] += 1u;                                     /* 0x0325AE move.b (a1)+,d1 */
        r->d[1] = (r->d[1] & 0xFFFFFF00u) | byte;
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(int16_t)(int8_t)byte; /* 0x0325B0 ext.w d1 */
        i = (int16_t)(int8_t)byte;
        if (i < 0) {
            w = rd16(m, a2 + 2u * (uint32_t)(uint16_t)(-i));
            w = (uint16_t)(0u - w);
        } else {
            w = rd16(m, a2 + 2u * (uint32_t)(uint16_t)i);
        }
        r->d[1] = (r->d[1] & 0xFFFF0000u) | (uint16_t)(w + (uint16_t)r->d[2]);
    }
    r->d[1] &= 0x0FFF0FFFu;                                /* 0x0325C4 andi.l #$fff0fff,d1 */

    /* 0x0325CA move.l (a1),d6 ; 0x0325CC..0x0325D4 */
    d6 = rd32(m, r->a[1]);
    r->d[6] = d6;
    r->d[0] = d6;
    d6 &= 0x00FFFFFFu;
    r->d[6] = d6;
    a4 = d6;
    r->a[4] = a4;
    r->d[0] = (r->d[0] << 4) | (r->d[0] >> 28);                           /* 0x0325D6 rol.l #$4,d0 */
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] & 0x000Cu); /* 0x0325D8 andi.w #$c,d0 */

    /* 0x0325DC jmp ([0x32748,pc,d0.w]) : only entry 0 can be reached here
       (the stream's top byte is 0x00). */
    if ((uint16_t)r->d[0] != 0u)
        return -1;                          /* no capture reaches it yet, not counted */

    /* ---- 0x032758 (caseD_0) ------------------------------------------- */
    type = rd8(m, a4);
    a4 += 1u;
    r->a[4] = a4;
    r->d[6] = (r->d[6] & 0xFFFFFF00u) | type;             /* move.b (a4)+,d6 */

    if ((type & 0x80u) != 0u)
        goto L32854;
    if (type == 0u)
        goto L3280C;

    /* 0x032762 move.b (a4)+,d7 ; 0x032764 beq.b $327c6 */
    {
        uint8_t d7 = rd8(m, a4);
        a4 += 1u;
        r->a[4] = a4;
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7;
        if (d7 == 0u)
            goto L327C6;

        /* 0x032766 move.w (a4),d0 ; .. 0x032772 bmi.w $32650 */
        w = rd16(m, a4);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(w << 3);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[0]);
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->a[0]);
        r->d[0] = (r->d[0] & 0xFFFF0000u) |
                  (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x6206u));
        if ((r->d[0] & 0x8000u) != 0u) {                  /* 0x032772 bmi.w $32650 */
            r->a[7] += 4u;
            return 0;
        }
        /* 0x032776 adda.w (a4)+,a4 */
        w = rd16(m, a4);
        a4 += 2u + (uint32_t)(int32_t)(int16_t)w;
        r->a[4] = a4;
        /* 0x032778 andi.w #$ff,d5 */
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0xFFu);
        SPR_TILE(0x7400u);                                 /* 0x03277C..0x03277E */
        SPR_DATA();                                        /* 0x032782..0x032784 */
        /* 0x032786 andi.w #$ff,d6 ; 0x03278A andi.w #$ff,d7 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | (r->d[6] & 0xFFu);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (r->d[7] & 0xFFu);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x03278E subq.w #$1,d7 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 1u); /* 0x032792 subq.w #$1,d0 */
        if ((int16_t)(uint16_t)r->d[0] < 0) {
            r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] - 1u); /* 0x032796 */
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[7] & 0xFFFFu);              /* 0x032798 move.w d7,d0 */
            SPR_TILE(0xCC00u);                             /* 0x03279A..0x03279C */
            SPR_DATA();                                    /* 0x0327A0..0x0327A2 */
        }
        for (;;) {
            SPR_TILE(0x7C00u);                             /* 0x0327A4..0x0327A6 */
            SPR_DATA();                                    /* 0x0327AA..0x0327AC */
            {   /* 0x0327AE dbra d0,$327a4 */
                uint16_t c = (uint16_t)((uint16_t)r->d[0] - 1u);
                r->d[0] = (r->d[0] & 0xFFFF0000u) | c;
                if (c != 0xFFFFu)
                    continue;
            }
            break;
        }
        for (;;) {
            /* 0x0327B2 dbra d6,$32798 */
            uint16_t c = (uint16_t)((uint16_t)r->d[6] - 1u);
            r->d[6] = (r->d[6] & 0xFFFF0000u) | c;
            if (c == 0xFFFFu)
                break;
            r->d[0] = (r->d[0] & 0xFFFF0000u) | (r->d[7] & 0xFFFFu); /* 0x032798 move.w d7,d0 */
            SPR_TILE(0xCC00u);
            SPR_DATA();
            for (;;) {
                SPR_TILE(0x7C00u);
                SPR_DATA();
                {
                    uint16_t c2 = (uint16_t)((uint16_t)r->d[0] - 1u);
                    r->d[0] = (r->d[0] & 0xFFFF0000u) | c2;
                    if (c2 != 0xFFFFu)
                        continue;
                }
                break;
            }
        }
        SPR_TAIL(r->d[1], r->d[4]);               /* 0x0327B6..0x0327C4 */
        r->a[7] += 4u;
        return 0;
    }

L327C6:
    /* 0x0327C6..0x0327FA */
    w = rd16(m, a4);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(w << 3);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->a[0]);
    r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x6206u));
    if ((r->d[0] & 0x8000u) != 0u) {                        /* 0x0327D2 bmi.w $32650 */
        r->a[7] += 4u;
        return 0;
    }
    w = rd16(m, a4);
    a4 += 2u + (uint32_t)(int32_t)(int16_t)w;               /* 0x0327D6 adda.w (a4)+,a4 */
    r->a[4] = a4;
    r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0xFFu); /* 0x0327D8 andi.w #$ff,d5 */
    SPR_TILE(0xC400u);                                      /* 0x0327DC..0x0327DE */
    SPR_DATA();                                             /* 0x0327E2..0x0327E4 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (r->d[6] & 0xFFu); /* 0x0327E6 andi.w #$ff,d6 */
    r->d[6] = (r->d[6] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[6] - 2u); /* 0x0327EA */
    if ((int16_t)(uint16_t)r->d[6] >= 0) {
        for (;;) {
            SPR_TILE(0xCC00u);                              /* 0x0327EE..0x0327F0 */
            SPR_DATA();                                     /* 0x0327F4..0x0327F6 */
            {
                uint16_t c = (uint16_t)((uint16_t)r->d[6] - 1u);
                r->d[6] = (r->d[6] & 0xFFFF0000u) | c;
                if (c != 0xFFFFu)
                    continue;
            }
            break;
        }
    }
    SPR_TAIL(r->d[1], r->d[4]);                    /* 0x0327FC..0x03280A */
    r->a[7] += 4u;
    return 0;

L3280C:
    /* 0x03280C..0x032852 */
    {
        uint8_t d7 = rd8(m, a4);
        a4 += 1u;
        r->a[4] = a4;
        r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7;
        w = rd16(m, a4);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(w << 3);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[0]);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->a[0]);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x6206u));
        if ((r->d[0] & 0x8000u) != 0u) {
            r->a[7] += 4u;
            return 0;
        }
        w = rd16(m, a4);
        a4 += 2u + (uint32_t)(int32_t)(int16_t)w;
        r->a[4] = a4;
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0xFFu);
        SPR_TILE(0x7400u);
        SPR_DATA();
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (r->d[7] & 0xFFu);
        r->d[7] = (r->d[7] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[7] - 2u);
        if ((int16_t)(uint16_t)r->d[7] >= 0) {
            for (;;) {
                SPR_TILE(0x7C00u);
                SPR_DATA();
                {
                    uint16_t c = (uint16_t)((uint16_t)r->d[7] - 1u);
                    r->d[7] = (r->d[7] & 0xFFFF0000u) | c;
                    if (c != 0xFFFFu)
                        continue;
                }
                break;
            }
        }
        SPR_TAIL(r->d[1], r->d[4]);
        r->a[7] += 4u;
        return 0;
    }

L32854:
    /* 0x032854..0x032876 */
    {
        uint16_t w2;
        r->d[0] = 0u;                                       /* 0x032854 moveq #$0,d0 */
        w2 = (uint16_t)rd8(m, a4);                          /* 0x032856 move.b (a4),d0 */
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(w2 << 3);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)(0u - (uint16_t)r->d[0]);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] + (uint16_t)r->a[0]);
        r->d[0] = (r->d[0] & 0xFFFF0000u) | (uint16_t)((uint16_t)r->d[0] - rd16(m, a5 + 0x6206u));
        if ((r->d[0] & 0x8000u) != 0u) {                    /* 0x032862 bmi.w $32650 */
            r->a[7] += 4u;
            return 0;
        }
        r->d[5] = (r->d[5] & 0xFFFF0000u) | (r->d[5] & 0xFFu);   /* 0x032866 */
        r->d[6] = (r->d[6] & 0xFFFF0000u) | ((r->d[6] & 0xFFu) & 0x7Fu); /* 0x03286A */
        if ((uint16_t)r->d[6] == 0u) {                      /* 0x03286E beq.b $328e2 */
            r->a[0] -= 8u;                                  /* 0x0328E2 */
            wr16(m, r->a[0], (uint16_t)r->d[5]);
            r->a[0] -= 4u; wr32(m, r->a[0], r->d[1]);
            r->a[0] -= 2u; wr16(m, r->a[0], (uint16_t)r->d[4]);
            r->a[0] -= 2u; wr16(m, r->a[0], rd16(m, r->a[4] + 1u));
            r->a[7] += 4u;
            return 0;
        }
        {
            uint8_t d7 = rd8(m, a4);
            a4 += 1u;
            r->d[7] = (r->d[7] & 0xFFFFFF00u) | d7;         /* 0x032872 */
            a4 += (uint32_t)d7;                             /* 0x032874 adda.w d7,a4 */
            r->a[4] = a4;
        }
        switch ((uint16_t)r->d[6]) {
        case 12u: d_32F26(m, r); break;
        case 11u: d_33088(m, r); break;
        case 6u:  d_330CA(m, r); break;
        default:
            return -1;                                      /* other table entries: no capture reaches them */
        }
        r->a[7] += 4u;
        return 0;
    }
}
