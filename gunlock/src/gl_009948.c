/* ROM 0x009948: Update diagnostic display controls from the buffered input byte. */
#include "gl_auto.h"

/* ROM 0x0099E6: Report an active-low key press and repeat it after 20 polls. */
static int poll_key(const f3mem_t *m, f3regs_t *r)
{
    uint32_t state = r->a[1];
    if ((rd8(m, r->a[0]) & (1u << r->d[0])) != 0u) {      /* 0x0099E6..0x0099E8 */
        wr16(m, state, 0u);                               /* 0x009A10 */
        r->d[0] = 0u;                                      /* 0x009A12 */
    } else if (rd8(m, state) == 0u) {                      /* 0x0099EA..0x0099EC */
        wr16(m, state, 0xFF00u);                          /* 0x0099EE */
        r->d[0] = UINT32_MAX;                              /* 0x0099F2 */
    } else {
        uint8_t ticks = rd8(m, state + 1u) + 1u;          /* 0x0099F6 */
        wr8(m, state + 1u, ticks);
        if (ticks >= 20u) {                                /* 0x0099FA..0x009A00 */
            wr8(m, state + 1u, 20u);                       /* 0x009A06 */
            r->d[0] = UINT32_MAX;                          /* 0x009A0C */
        } else {
            r->d[0] = 0u;                                  /* 0x009A02 */
        }
    }
    r->a[7] += 4u;                                       /* 0x0099F4, 0x009A04, 0x009A0E, 0x009A14 */
    return r->d[0] != 0u;
}

int Gl_009948(const f3mem_t *m, f3regs_t *r)
{
    uint32_t input = r->a[5] - 0x7F67u;
    uint32_t frame = r->a[6];
    uint32_t code = frame - 0x20u;
    uint32_t color = frame - 0x1Eu;
    uint32_t step = frame - 0x1Cu;

    r->a[0] = input;                                      /* 0x009948 */
    r->d[0] = 1u;                                         /* 0x00994C */
    r->a[1] = frame - 0x1Au;                             /* 0x00994E */
    push_long(m, r, 0x009956u);                           /* 0x009952 */
    if (poll_key(m, r)) {                                 /* 0x009956 */
        r->d[0] = set_word(r->d[0], rd16(m, step));        /* 0x009958 */
        wr16(m, code, rd16(m, code) + (uint16_t)r->d[0]);  /* 0x00995C */
    }

    r->a[0] = input;                                      /* 0x009960 */
    r->d[0] = 0u;                                         /* 0x009964 */
    r->a[1] = frame - 0x18u;                             /* 0x009966 */
    push_long(m, r, 0x00996Eu);                           /* 0x00996A */
    if (poll_key(m, r)) {                                 /* 0x00996E */
        r->d[0] = set_word(r->d[0], rd16(m, step));        /* 0x009970 */
        wr16(m, code, rd16(m, code) - (uint16_t)r->d[0]);  /* 0x009974 */
    }

    r->a[0] = input;                                      /* 0x009978 */
    r->d[0] = 4u;                                         /* 0x00997C */
    r->a[1] = frame - 0x16u;                             /* 0x00997E */
    push_long(m, r, 0x009986u);                           /* 0x009982 */
    if (poll_key(m, r))                                   /* 0x009986 */
        wr16(m, color, rd16(m, color) + 1u);              /* 0x009988 */

    r->a[0] = input;                                      /* 0x00998C */
    r->d[0] = 5u;                                         /* 0x009990 */
    r->a[1] = frame - 0x14u;                             /* 0x009992 */
    push_long(m, r, 0x00999Au);                           /* 0x009996 */
    if (poll_key(m, r))                                   /* 0x00999A */
        wr16(m, color, rd16(m, color) - 1u);              /* 0x00999C */
    wr16(m, color, rd16(m, color) & 0xFFu);                /* 0x0099A0 */

    r->a[0] = input;                                      /* 0x0099A6 */
    r->d[0] = 3u;                                         /* 0x0099AA */
    r->a[1] = frame - 0x12u;                             /* 0x0099AC */
    push_long(m, r, 0x0099B4u);                           /* 0x0099B0 */
    if (poll_key(m, r)) {                                 /* 0x0099B4 */
        uint16_t next = rd16(m, step) + 1u;               /* 0x0099B6 */
        wr16(m, step, next > 14u ? 1u : next);             /* 0x0099BA..0x0099C2 */
    }

    r->a[0] = input;                                      /* 0x0099C8 */
    r->d[0] = 2u;                                         /* 0x0099CC */
    r->a[1] = frame - 0x10u;                             /* 0x0099CE */
    push_long(m, r, 0x0099D6u);                           /* 0x0099D2 */
    if (poll_key(m, r)) {                                 /* 0x0099D6 */
        uint16_t next = rd16(m, step) - 1u;               /* 0x0099D8 */
        wr16(m, step, next == 0u ? 14u : next);            /* 0x0099DC..0x0099DE */
    }
    r->a[7] += 4u;                                       /* 0x0099E4 */
    return 0;
}
