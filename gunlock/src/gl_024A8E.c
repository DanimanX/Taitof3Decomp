/* ROM 0x024A8E: Dispatch the stage transition by D6 and update camera position and velocity. */
#include "gl_auto.h"

/* ROM 0x0B562A: Return early when the sound command is disabled. */
static int sound_command(const f3mem_t *m, f3regs_t *r)
{
    uint32_t b = r->a[5];
    if ((int8_t)rd8(m,b-0x5D1C)<0 || /* 0x0B562A, 0x0B562E */
        (rd8(m,b-0x5D50) && rd8(m,b-0x5CF7))) /* 0x0B5630..0x0B563A */
        return -1;
    r->a[7] += 4; /* 0x0B563C */
    return 0;
}

int Gl_024A8E(const f3mem_t *m, f3regs_t *r)
{
    uint32_t pos = r->a[5]-0x7F44, local = r->a[6]-16;
    uint32_t *d = r->d;
    switch (rd32(m,0x024A94+4*(int16_t)d[6])) { /* 0x024A8E */
    case 0x024AA0:
        if ((int32_t)d[4] >= (int32_t)0xFF310000u) { /* 0x024AA0, 0x024AA6 */
            d[0] = 0xFF300000u; /* 0x024AAC */
            d[1] = d[4]; /* 0x024AB2 */
            d[0] = (int32_t)(d[0]-d[1]) >> 5; /* 0x024AB4, 0x024AB6 */
            d[1] += d[0]; /* 0x024AB8 */
            d[4] = d[1]; /* 0x024ABA */
            goto advance; /* 0x024ABC */
        }
        d[6] = 1; /* 0x024AA8, 0x024AAA */
        /* fall through */
    case 0x024ABE:
        if ((int16_t)rd16(m,pos)<=48) goto advance; /* 0x024ABE, 0x024AC4 */
        d[5] = 0xAAAA; /* 0x024AC6 */
        d[6] = 2; /* 0x024ACC */
        push_word(m,r,80); /* 0x024ACE */
        push_long(m,r,0x024AD8); /* 0x024AD2 */
        if (sound_command(m,r)<0) return -1;
        r->a[7] += 2; /* 0x024AD8 */
        wr16(m,r->a[5]-0x5CE2,1); /* 0x024ADA */
        /* fall through */
    case 0x024AE0:
        d[0] = (int32_t)(0xFFFE0000u-rd32(m,pos)) >> 5; /* 0x024AE0..0x024AEA */
        if ((int32_t)d[0]>(int32_t)d[5]) /* 0x024AEC, 0x024AEE */
            d[5] = d[0]; /* 0x024AF0, 0x024AF2 */
        else {
            d[5] -= 0x800; /* 0x024AF4 */
            if ((int32_t)d[5]<-40960) d[5] = 0xFFFF6000u; /* 0x024AFA..0x024B02 */
        }
        wr32(m,pos,rd32(m,pos)+d[5]); /* 0x024B08 */
        r->pc = (int32_t)rd32(m,pos)<0 ? 0x024BD2 : 0x024B26; /* 0x024B0C, 0x024B0E */
        return 0;
    default:
        return -1;
    }
advance:
    d[1] = rd32(m,local)+0xAAAA; /* 0x024B12, 0x024B16 */
    wr32(m,local,d[1]); /* 0x024B1C */
    d[1] += d[4]; /* 0x024B20 */
    wr32(m,pos,d[1]); /* 0x024B22 */
    r->pc = 0x024B26;
    return 0;
}
