#include <stdio.h>
#include <stdlib.h>
#include "hardware.h"
#include "video.h"
#include "protect.h"

/* Main memory above $4000 is full; this one-time boot check lives in the
 * otherwise unused LOWCODE area below hi-res page 1 ($0803-$1FFF). */
#pragma code-name (push, "LOWCODE")
#pragma rodata-name (push, "LOWCODE")

/* Manual-lookup protection: the player must type the 6-digit code with the
 * number (1-5) shown on screen, from the "Apprentice's Code Ledger" (manual,
 * Appendix E). Codes are kept XOR-masked so they do not appear as readable
 * numbers in the program file. Two wrong codes end the program. */
#define CODE_MASK 0x3A5C7UL
#define CODE_COUNT 5
#define MAX_TRIES 2
static const unsigned long ledger[CODE_COUNT] = {
    523090UL ^ CODE_MASK, 477405UL ^ CODE_MASK, 486678UL ^ CODE_MASK,
    954363UL ^ CODE_MASK, 638266UL ^ CODE_MASK
};

static char buf[41];

static unsigned long read_code(void)
{
    unsigned char k, n = 0, i;
    unsigned long value;
    char digits[6];
    key_wait_release();
    for (;;) {
        for (i = 0; i < 6; ++i)
            text_char(17 + i, 14, i < n ? digits[i] : '-', i == n);
        do { wait_frame(); k = key_read(); } while (!k);
        if (k >= '0' && k <= '9' && n < 6) {
            digits[n++] = k; sound_key();
        } else if ((k == 8 || k == 127) && n) {
            --n; sound_key();
        } else if (k == 13 && n == 6) {
            break;
        } else {
            sound_error();
        }
    }
    value = 0;
    for (i = 0; i < 6; ++i) value = value * 10 + (digits[i] - '0');
    return value;
}

static void pirate_report(unsigned char last)
{
    text_mode(0);
    text_at(0, 0, "========================================");
    text_at(2, 1, "THE VILLAGE GAZETTE  * SPECIAL EXTRA *");
    text_at(0, 2, "========================================");
    text_at(3, 4, "SOFTWARE PIRATE SPOTTED AT THE");
    text_at(3, 5, "FISH MARKET!  FELIX SAYS: NO WAY!");
    text_at(1, 7, "This morning a stranger sat down at");
    text_at(1, 8, "Felix's keyboard and gave the WRONG");
    text_at(1, 9, "code from the Apprentice's Ledger.");
    text_at(1, 11, "Village officials suspect a software");
    text_at(1, 12, "pirate is using an unlicensed copy.");
    text_at(1, 14, "\"I hire apprentices, not pirates!\"");
    text_at(1, 15, "said Felix, his tail puffed up. \"Real");
    text_at(1, 16, "apprentices keep the manual handy.\"");
    text_at(1, 18, "Pirates found typing on the docks will");
    text_at(1, 19, "be fed to the seagulls. Film at 11.");
    text_at(1, 22, last ? "Felix has closed the shop. RETURN quits." :
        "One more chance. Press RETURN.");
    sound_miss(); sound_miss();
    key_wait_release();
    while (key_read() != 13) wait_frame();
}

void copy_protection(unsigned int *seed)
{
    unsigned char k, entry, tries;
    text_mode(0);
    text_at(5, 3, "TYPING WITH TYPER FELIX");
    text_at(12, 5, " /\\_/\\");
    text_at(12, 6, "( o.o )");
    text_at(12, 7, " > ^ <");
    text_at(2, 10, "Felix only hires apprentices who");
    text_at(2, 11, "own the official manual.");
    text_at(2, 14, "Get your manual, then press RETURN.");
    key_wait_release();
    do { wait_frame(); ++*seed; k = key_read(); } while (k != 13);
    entry = (unsigned char)(*seed % CODE_COUNT);
    for (tries = 1; ; ++tries) {
        text_mode(0);
        text_at(4, 2, "APPRENTICE'S CODE LEDGER CHECK");
        text_at(2, 5, "Open your manual to the Apprentice's");
        text_at(2, 6, "Code Ledger (Appendix E).");
        sprintf(buf, "Felix needs CODE NUMBER %u.", entry + 1);
        text_at(2, 9, buf);
        text_at(2, 10, "Type its six digits.");
        text_at(9, 14, "CODE:");
        text_at(2, 18, "DELETE or LEFT ARROW erases.");
        text_at(2, 19, "Press RETURN when done.");
        if ((read_code() ^ CODE_MASK) == ledger[entry]) {
            sound_win();
            return;
        }
        pirate_report(tries >= MAX_TRIES);
        if (tries >= MAX_TRIES) {
            text_mode(0);
            exit(1);
        }
        /* Ask for a different code number on the second attempt. */
        entry = (unsigned char)((entry + 1 + *seed % (CODE_COUNT - 1)) % CODE_COUNT);
    }
}

#pragma rodata-name (pop)
#pragma code-name (pop)
