/* ROM 0x059296: update and render two rings of moving objects, spawning effects at their thresholds. */
#include "gl_auto.h"
#include <stdbool.h>

/* ROM 0x0B55EA: copy one length-prefixed packet into the sound ring. */
static uint16_t copy_sound_packet(const f3mem_t *m, f3regs_t *r, uint32_t fifo, uint16_t ring)
{
    /* 0x0B55EA–0x0B5604: advance the ring position modulo 0x400 for each byte. */
    unsigned length = rd8(m, fifo);
    for (unsigned i = 0; i < length; ++i) {
        wr8(m, r->a[1] + (uint32_t)(int16_t)ring, rd8(m, fifo + i));
        ring = (ring + 1u) & 0x03FFu;
    }
    r->a[7] += 4u; /* 0x0B5608 rts */
    return ring;
}

/* ROM 0x0B574E: send a sound command and update its channel cache. */
static void send_sound(const f3mem_t *m, f3regs_t *r)
{
    /* 0x0B5750 through 0x0B5768: decode the channel and save its cache address. */
    uint32_t a0 = r->a[0];
    uint16_t index = (uint16_t)((rd8(m, a0) - 1u) * 8u);
    index = (index & 0xFF00u) | (uint8_t)(index + rd8(m, a0 + 2u));
    uint32_t cache = r->a[5] + 0x7075u + (uint32_t)(int16_t)index;
    push_long(m, r, cache);
    uint8_t old = rd8(m, cache);
    uint32_t fifo = r->a[5] + 0x7122u;
    uint16_t ring = (uint16_t)r->d[1];
    /* 0x0B576A / 0x0B577E / 0x0B5798: build each length-prefixed packet. */
    const uint16_t headers[] = {0x058Fu, 0x068Du, 0x068Eu};
    const uint32_t returns[] = {0x0B577Eu, 0x0B5798u, 0x0B57B2u};
    const uint8_t fields[][4] = {
        {rd8(m, a0), rd8(m, a0 + 2u), old, 0u},
        {rd8(m, a0), rd8(m, a0 + 2u), rd8(m, a0 + 3u), rd8(m, a0 + 4u)},
        {rd8(m, a0), rd8(m, a0 + 2u), rd8(m, a0 + 5u), rd8(m, a0 + 1u)},
    };
    for (unsigned packet = old == 0u ? 1u : 0u; packet < 3u; ++packet) {
        unsigned len = headers[packet] >> 8;
        wr16(m, fifo, headers[packet]);
        for (unsigned i = 0; i < len - 2u; ++i)
            wr8(m, fifo + 2u + i, fields[packet][i]);
        /* 0x0B577A / 0x0B5794 / 0x0B57AE bsr */
        push_long(m, r, returns[packet]);
        ring = copy_sound_packet(m, r, fifo, ring);
    }
    r->d[1] = set_word(r->d[1], ring);
    /* 0x0B57B2 movea.l; 0x0B57B4 move.b; 0x0B57B8 rts */
    wr8(m, rd32(m, r->a[7]), rd8(m, a0 + 5u));
    r->a[7] += 8u;
}

/* ROM 0x0B563E: dispatch an enabled sound request through the sound table. */
static int dispatch_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    /* 0x0B563E tst.b; 0x0B5642 bmi */
    if ((rd8(m, a5 - 0x7F5Cu) & 0x80u) != 0u) {
        r->a[7] += 4u;
        return 0;
    }
    /* 0x0B5644 movem.l d0-d2/a0-a2,-(a7) */
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->a[i]);
    for (int i = 2; i >= 0; --i)
        push_long(m, r, r->d[i]);
    /* 0x0B5648 through 0x0B565C: reject disabled or out-of-range requests. */
    int16_t sound = (int16_t)rd16(m, r->a[7] + 0x1Cu);
    if (rd8(m, a5 + 0x70A0u) == 0u && sound >= 0 &&
        sound <= (int16_t)rd16(m, 0x0B5EB4u)) {
        /* 0x0B565E through 0x0B567E: load the ring offset and dispatch the packet type. */
        r->a[1] = 0xC00000u;
        r->d[1] = set_word(r->d[1], rd16(m, 0xC00480u) >> 1);
        uint32_t a0 = rd32(m, rd32(m, a5 + 0x709Cu) + 4u * (uint16_t)sound);
        uint32_t target = 0x0B568Eu + (uint32_t)(int16_t)rd16(m, 0x0B568Eu + 2u * rd8(m, a0));
        r->a[0] = a0 + 1u;
        push_long(m, r, 0x0B5682u);
        if (target != 0x0B574Eu)
            return -1;
        send_sound(m, r);
        /* 0x0B5682 add.w; 0x0B5684 move.w */
        wr16(m, 0xC00480u, (uint16_t)(r->d[1] * 2u));
    }
    /* 0x0B5688 movem.l; 0x0B568C rts */
    for (unsigned i = 0; i < 3u; ++i)
        r->d[i] = rd32(m, r->a[7] + 4u * i);
    for (unsigned i = 0; i < 3u; ++i)
        r->a[i] = rd32(m, r->a[7] + 12u + 4u * i);
    r->a[7] += 28u;
    return 0;
}

/* ROM 0x0B562A: gate a sound request on the current game and sound state. */
static int request_sound(const f3mem_t *m, f3regs_t *r)
{
    uint32_t a5 = r->a[5];
    /* 0x0B562A tst.b; 0x0B562E bmi; 0x0B5630 tst.b; 0x0B5634 beq
       0x0B5636 tst.b; 0x0B563A bne */
    if ((rd8(m, a5 - 0x5D1Cu) & 0x80u) != 0u ||
        (rd8(m, a5 - 0x5D50u) != 0u && rd8(m, a5 - 0x5CF7u) != 0u))
        return dispatch_sound(m, r);
    /* 0x0B563C rts */
    r->a[7] += 4u;
    return 0;
}

static void allocate_slot(const f3mem_t *m, f3regs_t *r, uint32_t bank, uint32_t stride,
                          uint32_t toggle, uint32_t table)
{
    /* 0x03A3B8 / 0x03A606: save D7 and search the bank in alternating directions. */
    push_long(m, r, r->d[7]);
    toggle += r->a[5];
    uint8_t direction = (uint8_t)~rd8(m, toggle);
    wr8(m, toggle, direction);
    r->a[1] = 0u;
    for (unsigned i = 0; i < 48u; ++i) {
        uint32_t slot = bank + stride * ((direction & 0x80u) != 0u ? 47u - i : i);
        if (rd16(m, slot) != 0u)
            continue;
        /* 0x03A3FC / 0x03A64A: initialize the selected slot from the handler table. */
        r->a[1] = slot;
        wr16(m, slot, (uint16_t)r->d[3]);
        wr32(m, slot + 4u, rd32(m, table + 4u * (uint32_t)(int16_t)r->d[3]));
        for (unsigned j = 0; j < 3u; ++j)
            wr32(m, slot + 8u + 4u * j, r->d[j]);
        wr32(m, slot + 0x40u, r->d[4]);
        wr32(m, slot + 0x3Cu, 0u);
        wr16(m, slot + 0x34u, 0u);
        wr16(m, slot + 0x3Au, 0u);
        wr16(m, slot + 0x24u, 0x7FFu);
        wr16(m, slot + 0x26u, 0x7FFu);
        break;
    }
    /* 0x03A428 / 0x03A676: restore D7 and return. */
    r->d[7] = rd32(m, r->a[7]);
    r->a[7] += 8u;
}

/* ROM 0x03A606: allocate a compact effect slot. */
static void allocate_effect(const f3mem_t *m, f3regs_t *r)
{
    allocate_slot(m, r, 0x41C608u, 0x80u, 0x620Du, 0x0394B4u);
}

/* ROM 0x03A3B8: allocate a full-size object slot. */
static void allocate_object(const f3mem_t *m, f3regs_t *r)
{
    allocate_slot(m, r, 0x414208u, 0x180u, 0x6209u, 0x03904Cu);
}

static uint32_t divs_word(uint32_t numerator, uint32_t denominator)
{
    int32_t divisor = (int16_t)denominator;
    int64_t quotient = (int64_t)(int32_t)numerator / divisor;
    if (quotient < -32768 || quotient > 32767)
        return numerator;
    int32_t remainder = (int32_t)numerator % divisor;
    return ((uint32_t)(uint16_t)remainder << 16) | (uint16_t)quotient;
}

static uint32_t scale_angle(uint32_t angle, uint16_t radius)
{
    return (uint32_t)((int32_t)(int16_t)((int32_t)angle >> 6) * (int16_t)radius);
}

/* ROM 0x059716: detach a member of the first ring into an object slot. */
/* ROM 0x05978A: detach a member of the second ring into an object slot. */
static void detach(const f3mem_t *m, f3regs_t *r, uint32_t part, uint16_t phase, bool second)
{
    uint32_t obj = r->a[4];
    /* 0x059716–0x05972E / 0x05978A–0x0597A2: mark the member and save drawing arguments. */
    wr8(m, part + 6u, 0xFFu);
    wr16(m, obj + 0x278u, rd16(m, obj + 0x278u) + 1u);
    wr16(m, obj + 0x28Cu, (uint16_t)r->d[0]);
    wr16(m, obj + 0x28Eu, (uint16_t)r->d[1]);
    wr32(m, obj + 0x288u, r->d[2]);
    wr16(m, obj + 0x290u, (uint16_t)r->d[3]);
    wr16(m, obj + 0x2E2u, (uint16_t)r->d[4]);

    /* 0x059732–0x059752 / 0x0597A6–0x0597CE: undo projection and create the detached object. */
    int32_t divisor = (int16_t)(((int32_t)r->d[2] >> 8) + 0x100);
    r->d[0] = (uint32_t)((int16_t)r->d[0] * divisor) + rd32(m, r->a[5] - 0x2968u);
    r->d[1] = (uint32_t)((int16_t)r->d[1] * divisor);
    r->d[4] = (uint16_t)((phase >> 4) + (uint16_t)r->d[7]);
    if (second)
        r->d[4] |= 0x01000000u;
    r->d[3] = 0x3Eu;
    push_long(m, r, second ? 0x0597D4u : 0x059758u);
    allocate_object(m, r);
    /* 0x059758–0x059770 / 0x0597D4–0x0597EC: copy motion and parent data on success. */
    if (r->a[1] != 0u) {
        uint32_t slot = r->a[1];
        wr32(m, slot + 0x20u, rd32(m, part + 8u));
        wr16(m, slot + 0x24u, rd16(m, obj + 0x28Cu));
        wr16(m, slot + 0x26u, rd16(m, obj + 0x28Eu));
        wr32(m, slot + 0x88u, obj);
        wr16(m, slot + 0x62u, (uint16_t)r->d[5]);
    }
    /* 0x059774–0x059788 / 0x0597F0–0x059804: restore drawing arguments and return. */
    r->d[0] = set_word(r->d[0], rd16(m, obj + 0x28Cu));
    r->d[1] = set_word(r->d[1], rd16(m, obj + 0x28Eu));
    r->d[2] = rd32(m, obj + 0x288u);
    r->d[3] = set_word(r->d[3], rd16(m, obj + 0x290u));
    r->d[4] = set_word(r->d[4], rd16(m, obj + 0x2E2u));
    r->a[7] += 4u;
}

static int launch_effect(const f3mem_t *m, f3regs_t *r, uint16_t angle, bool second)
{
    uint32_t obj = r->a[4];
    uint16_t radius = second ? 0x38u : 0x48u;
    /* 0x0592E8–0x05933E / 0x059490–0x0594E6: derive effect position from the ring angle. */
    r->d[0] = set_word(r->d[0], angle);
    r->d[2] = set_word(r->d[2], angle);
    push_long(m, r, second ? 0x0594A4u : 0x0592FCu);
    Gl_00A3F6(m, r);
    r->d[6] = scale_angle(r->d[0], radius);
    r->d[1] = r->d[6] + rd32(m, obj + 0xCu) + 0x1000u;
    r->d[0] = set_word(r->d[1], (uint16_t)r->d[2]);
    push_long(m, r, second ? 0x0594C0u : 0x059318u);
    Gl_00A454(m, r);
    r->d[5] = scale_angle(r->d[0], radius);
    r->d[0] = r->d[5] + rd32(m, obj + 8u);
    uint32_t depth = rd32(m, obj + 0x10u);
    r->d[2] = depth + (second ? 0x1F00u : 0x1300u);
    r->d[3] = set_word(r->d[3], 0x1Eu);
    r->d[4] = ((uint32_t)rd16(m, obj + 0x46u) << 16) | (uint16_t)(depth >> 8);

    /* 0x059340 / 0x0594E8 movem; 0x059344 / 0x0594EC jsr; 0x05934A / 0x0594F2 beq. */
    push_long(m, r, r->d[6]);
    push_long(m, r, r->d[5]);
    push_long(m, r, second ? 0x0594F2u : 0x05934Au);
    allocate_effect(m, r);
    uint32_t slot = r->a[1];
    if (slot == 0u)
        wr16(m, r->a[5] - 0x5CE4u, 0xFFFFu); /* 0x05937A / 0x059516 */
    /* 0x05934C / 0x059380 / 0x0594F4 / 0x05951C movem */
    r->d[5] = rd32(m, r->a[7]);
    r->d[6] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    if (slot != 0u) {
        /* 0x059350–0x059374 / 0x0594F8–0x059510: sound and initial effect velocity. */
        push_word(m, r, 0x31u);
        push_long(m, r, second ? 0x059502u : 0x05935Au);
        if (request_sound(m, r) != 0)
            return -1;
        r->a[7] += 2u;
        if (second)
            wr32(m, obj + 0x20u, 0u);
        else {
            r->d[0] = rd32(m, obj + 0x20u);
            wr32(m, slot + 0x20u, 0u);
        }
        r->d[5] = (uint32_t)((int32_t)r->d[5] >> 7);
        r->d[6] = (uint32_t)((int32_t)r->d[6] >> 7);
        wr32(m, slot + 0x18u, r->d[5]);
        wr32(m, slot + 0x1Cu, r->d[6]);
    }
    return 0;
}

static int update_member(const f3mem_t *m, f3regs_t *r, bool second)
{
    uint32_t obj = r->a[4], part = r->a[3] + (second ? 0x80u : 0u);
    uint16_t phase = rd16(m, obj + (second ? 0xB2u : 0xB0u));
    uint16_t angle = ((phase >> 4) + (uint16_t)r->d[7]) & 0x3FFu;
    /* 0x0592D0 / 0x059478 tst.b; 0x0592D8 / 0x059480 tst.w */
    if (rd8(m, part + 6u) != 0u)
        return 0;

    uint16_t timer = rd16(m, part + 2u);
    if (timer != 0u) {
        /* 0x0592E0 / 0x059488: advance the firing countdown. */
        wr16(m, part + 2u, --timer);
        if (timer == 0u && launch_effect(m, r, angle, second) != 0)
            return -1;
        /* 0x059384–0x05939E / 0x059520–0x05953A: choose frame from ring angle. */
        r->d[4] = set_word(r->d[4], rd16(m, obj + 0x44u));
        r->d[1] = set_word(r->d[1], (r->d[7] >> 4) & 0x38u);
        r->d[5] = set_word(r->d[5], ((phase >> 4) & 0x7Fu) / 16u + (uint16_t)r->d[1]);
    } else {
        /* 0x0593A2–0x0593D6 / 0x059540–0x059578: expand the ring and compute scale. */
        wr16(m, part + 4u, rd16(m, part + 4u) + 2u);
        r->d[0] = rd32(m, part + 8u) + 8u;
        wr32(m, part + 8u, r->d[0]);
        uint32_t z = rd32(m, part + 0xCu) + r->d[0];
        wr32(m, part + 0xCu, z);
        r->d[5] = set_word(r->d[5], (rd16(m, part) + (second ? -1u : 1u)) & 0x3Fu);
        wr16(m, part, (uint16_t)r->d[5]);
        r->d[0] = (uint32_t)((int32_t)z >> 8);
        r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + 0x100u));
        if ((uint16_t)r->d[0] == 0u)
            return -1;
        r->d[1] = divs_word(second ? 0x13F00u : 0x13400u, r->d[0]);
        uint16_t scale = (uint16_t)(0x100u - r->d[1]);
        r->d[4] = (int16_t)scale < 0 ? 0u : set_word(r->d[4], scale);
    }
    wr16(m, part, (uint16_t)r->d[5]);

    /* 0x0593D8–0x059410 / 0x05957A–0x0595B0: project the ring center. */
    wr16(m, obj + 0x2F6u, (uint16_t)r->d[4]);
    uint32_t z = rd32(m, part + 0xCu);
    r->d[2] = (uint32_t)((int32_t)z >> 8);
    r->d[2] = set_word(r->d[2], (uint16_t)(r->d[2] + 0x100u));
    if ((uint16_t)r->d[2] == 0u)
        return -1;
    r->d[0] = divs_word(rd32(m, obj + 8u) - rd32(m, r->a[5] - 0x2968u), r->d[2]);
    r->d[1] = divs_word(rd32(m, obj + 0xCu) + 0x1000u, r->d[2]);
    uint32_t center = obj + (second ? 0x140u : 0x13Cu);
    wr16(m, center, (uint16_t)r->d[0]);
    wr16(m, center + 2u, (uint16_t)r->d[1]);
    r->d[3] = (uint32_t)((int16_t)(0x100u - r->d[4]) * (int16_t)rd16(m, part + 4u));
    r->d[3] = set_word(r->d[3], (uint16_t)((int16_t)r->d[3] >> 8));
    if (!second)
        wr16(m, obj + 0x2F8u, (uint16_t)r->d[3]);

    /* 0x059414–0x05942C / 0x0595B2–0x0595CE: advance the frame and look up sine. */
    r->d[5] = set_word(r->d[5], (rd16(m, part) + (second ? -1u : 1u)) & 0x3Fu);
    wr16(m, part, (uint16_t)r->d[5]);
    uint16_t radius = second ? rd16(m, obj + 0x150u) : (uint16_t)r->d[3];
    r->d[0] = set_word(r->d[0], angle);
    r->d[6] = set_word(r->d[6], angle);
    push_long(m, r, second ? 0x0595D4u : 0x059432u);
    Gl_00A3F6(m, r);
    r->d[0] = (uint32_t)((int32_t)scale_angle(r->d[0], radius) >> 8);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, center + 2u)));
    r->d[1] = set_word(r->d[1], (uint16_t)r->d[0]);
    /* 0x05943E–0x059450 / 0x0595E2–0x0595FA: look up cosine and set the drawing coordinates. */
    r->d[0] = set_word(r->d[0], (uint16_t)r->d[6]);
    push_long(m, r, second ? 0x0595EAu : 0x059446u);
    Gl_00A454(m, r);
    r->d[0] = (uint32_t)((int32_t)scale_angle(r->d[0], radius) >> 8);
    r->d[0] = set_word(r->d[0], (uint16_t)(r->d[0] + rd16(m, center)));
    r->d[2] = z;
    r->d[3] = set_word(r->d[3], rd16(m, obj + 0x46u));

    /* 0x059458–0x059460 / 0x0595FE–0x059606: detach members beyond the depth threshold. */
    if ((int32_t)(z - 0x4000u) >= 0) {
        push_long(m, r, second ? 0x05960Au : 0x059464u);
        detach(m, r, part, phase, second);
    }
    /* 0x059464–0x059474 / 0x05960A–0x05961A: queue the member sprite. */
    r->a[0] = second ? 0x0C1E66u : 0x0C1CE6u;
    push_long(m, r, r->a[3]);
    push_long(m, r, r->d[7]);
    push_long(m, r, second ? 0x05961Au : 0x059474u);
    if (Gl_029A60(m, r) != 0)
        return -1;
    r->d[7] = rd32(m, r->a[7]);
    r->a[3] = rd32(m, r->a[7] + 4u);
    r->a[7] += 8u;
    return 0;
}

int Gl_059296(const f3mem_t *m, f3regs_t *r)
{
    uint32_t obj = r->a[4];
    /* 0x059296–0x0592B2: update frame counters and ease angular speed toward zero. */
    wr16(m, obj + 0x2FAu, rd16(m, obj + 0x2FAu) + 1u);
    wr16(m, obj + 0x2FCu, rd16(m, obj + 0x2FCu) + 1u);
    int16_t speed = (int16_t)rd16(m, obj + 0x120u);
    if (speed != 0) {
        speed += speed < 0 ? 1 : -1;
        wr16(m, obj + 0x120u, (uint16_t)speed);
    }
    r->d[0] = set_word(r->d[0], (uint16_t)speed);
    /* 0x0592B6–0x0592C4: rotate the two rings in opposite directions. */
    wr16(m, obj + 0xB0u, (rd16(m, obj + 0xB0u) + speed) & 0x7FFu);
    wr16(m, obj + 0xB2u, (rd16(m, obj + 0xB2u) - speed) & 0x7FFu);
    /* 0x0592CA / 0x0592CE: set the first member pair and angular offset. */
    r->a[3] = obj + 0x160u;
    for (r->d[7] = 0u; r->d[7] < 0x400u; r->d[7] += 0x80u) {
        if (update_member(m, r, false) != 0 || update_member(m, r, true) != 0)
            return -1;
        /* 0x05961E–0x05962C: step to the next member pair. */
        r->a[3] += 0x10u;
    }
    r->a[7] += 4u; /* 0x059630 rts */
    return 0;
}
