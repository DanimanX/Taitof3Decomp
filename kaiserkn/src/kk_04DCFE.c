/* ROM 0x04DCFE: restore the stage object's script position and draw its current frame. */
#include "kk_auto.h"

/* ROM 0x04DC16: project the object's coordinates using a scroll layer or parallax. */
static int project_04DC16(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5], a6 = r->a[6];
    uint8_t index = rd8(m, a6 + 5u);
    r->d[1] = set_word(r->d[1], index);                 /* 0x04DC16, 0x04DC18 clr.w / move.b */
    if (index & 0x80u) {                                 /* 0x04DC1C bpl */
        uint8_t layer = rd8(m, a6 + 4u);
        r->d[1] = set_word(r->d[1], layer);              /* 0x04DC1E move.b */
        switch (layer) {                                 /* 0x04DC22 jmp via table at 0x04DC06 */
        case 0: case 2: return Kk_04DC28(m, r);
        case 1: return Kk_04DC38(m, r);
        case 3: return Kk_04DC48(m, r);
        default: return -1;
        }
    }

    uint16_t x = r->d[2] + rd16(m, a6);                  /* 0x04DC58 add.w */
    uint16_t y = r->d[3] + rd16(m, a6 + 2u);             /* 0x04DC5A add.w */
    x -= 0xA0u;                                          /* 0x04DC5E subi.w */
    x -= rd16(m, a5 - 0x7EC4u);                         /* 0x04DC62 sub.w */
    int16_t scale = (int16_t)rd16(m, a5 + 0x5694u + 2u * index);
    uint32_t product = (int32_t)(int16_t)x * scale;      /* 0x04DC66 muls.w */
    product <<= 4;                                       /* 0x04DC6C asl.l */
    r->d[2] = (product >> 16) | (product << 16);         /* 0x04DC6E swap */
    r->d[2] = set_word(r->d[2], r->d[2] + 0xA0u);       /* 0x04DC70 addi.w */
    r->d[3] = set_word(r->d[3], y - rd16(m, a5 - 0x7ECCu)); /* 0x04DC74 sub.w */
    r->a[7] += 4u;                                       /* 0x04DC78 rts */
    return 0;
}

/* ROM 0x04DBB6: clip the sprite horizontally using the width in its pointed-to descriptor. */
static int clip_04DBB6(const f3mem_t *m, f3regs_t *r)
{
    push_word(m, r, r->d[0]);                            /* 0x04DBB6 move.w d0,-(a7) */
    r->a[0] = 0x000A3FC4u;                               /* 0x04DBB8 lea */
    uint32_t entry = r->a[0] + 8 * (int16_t)r->d[0];
    int16_t offset = (int16_t)rd16(m, entry + 4u);        /* 0x04DBBE move.w */
    r->d[1] = set_word(r->d[1], offset);
    int columns = (int8_t)rd8(m, rd32(m, entry)) + 1;    /* 0x04DBC2, 0x04DBC6, 0x04DBC8 move.b indirect / ext.w / addq.w */
    int16_t x = (int16_t)r->d[2];
    if (!columns) goto clipped;                          /* 0x04DBCA beq */
    if (r->d[5] & 0x100u) {                              /* 0x04DBCC, 0x04DBD0 btst / beq */
        int16_t left = -(16 * columns + offset);         /* 0x04DBD2, 0x04DBD4, 0x04DBD6 lsl / add / neg */
        if (x <= left) goto clipped;                     /* 0x04DBD8, 0x04DBDA cmp / ble */
        r->d[1] = set_word(r->d[1], 320 - offset);       /* 0x04DBDC, 0x04DBDE neg / addi */
        if (x >= (int16_t)r->d[1]) goto clipped;         /* 0x04DBE2, 0x04DBE4 cmp / bge */
    } else {
        if (x <= offset) goto clipped;                   /* 0x04DBEC, 0x04DBEE cmp / ble */
        int16_t right = 16 * columns + offset + 320;     /* 0x04DBF0, 0x04DBF2, 0x04DBF4 lsl / add / addi */
        if (x >= right) goto clipped;                    /* 0x04DBF8, 0x04DBFA cmp / bge */
    }
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));       /* 0x04DBE6, 0x04DBFC move.w (a7)+,d0 */
    r->a[7] += 2u;
    return Kk_003E3C(m, r);                              /* 0x04DBE8, 0x04DBFE jmp */
clipped:
    r->d[0] = set_word(r->d[0], rd16(m, r->a[7]));       /* 0x04DC02 move.w (a7)+,d0 */
    r->a[7] += 6u;                                       /* 0x04DC04 rts */
    return 0;
}

/* ROM 0x04DBA4: project the position and look up the sprite code for this frame. */
static int draw_04DBA4(const f3mem_t *m, f3regs_t *r)
{
    push_long(m, r, 0x0004DBA8u);                        /* 0x04DBA4 jsr */
    int rc = project_04DC16(m, r);
    if (rc < 0) return rc;
    r->d[1] = set_word(r->d[1], rd16(m, r->a[2] + 4u)); /* 0x04DBA8 move.w */
    r->d[0] = rd8(m, r->a[6] + (int16_t)r->d[1]);        /* 0x04DBAC, 0x04DBAE moveq / move.b */
    r->d[0] = (uint16_t)(r->d[0] + rd16(m, r->a[6] + 6u)); /* 0x04DBB2 add.w */
    return clip_04DBB6(m, r);
}

int Kk_04DCFE(const f3mem_t *m, f3regs_t *r)
{
    r->a[6] = rd32(m, r->a[2] - 8u);                     /* 0x04DCFE movea.l */
    r->a[4] = r->a[6];                                   /* 0x04DD02 movea.l */
    r->a[4] += (int16_t)rd16(m, r->a[2]);                /* 0x04DD04 adda.w */
    /* 0x04DD06 bra.b 0x04DD6A */
    r->d[2] = 0u;                                        /* 0x04DD6A moveq */
    r->d[3] = 0u;                                        /* 0x04DD6C moveq */
    r->d[4] = rd16(m, r->a[6] + 8u);                     /* 0x04DD6E, 0x04DD70 moveq / move.w */
    r->d[5] = set_word(r->d[5], rd16(m, r->a[6] + 10u)); /* 0x04DD74 move.w */
    return draw_04DBA4(m, r);                            /* 0x04DD78 bra.w */
}
