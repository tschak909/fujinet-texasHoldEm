#ifdef BUILD_ZXSPECTRUM

/**
 * @brief   ZX Spectrum utilities: the clock and quitting to the lobby
 * @license gpl v. 3, see LICENSE for details
 */

#include <stdint.h>
#include <stdbool.h>
#include <string.h>
#include <arch/z80.h>
#include <fujinet-fuji.h>
#include "../platform-specific/graphics.h"
#include "../platform-specific/util.h"

// The ROM's frame counter, which its interrupt (IM 1, left on) counts up 50
// times a second. Not while the FujiNet card's window is in for a call: the
// card answers that interrupt, so the clock stands still for its length.
#define FRAMES (*(volatile uint16_t *)0x5C78)

// The card's mailbox at 2000h, window slot 2 (fujinet-firmware's
// pico/zxspectrum/firmware/include/fuji_mailbox.h), for its reset command
#define PORT_PAGE_B  0x293B
#define PORT_CONTROL 0x2A3B
#define PAGE_MAILBOX 0x48
#define CMD_SEQ      (*(volatile uint8_t *)0x2423)
#define CARD_REGS    ((volatile uint8_t *)0x2500)
#define REG_CARD_ARG 0x14
#define REG_CARD_CMD 0x1C
#define REG_CARD_SEQ 0x1D
#define CARD_RESET   1
#define RESET_CONFIG 1

static uint16_t timerStart;

void resetTimer()
{
  timerStart = FRAMES;
}

// In sixtieths of a second, as the shared code counts
int getTime()
{
  static uint16_t frames;

  frames = FRAMES - timerStart;
  return (int)(frames + frames / 5);
}

// The card takes a command when its sequence number changes; a reset never comes back
static void reset_to_config(void)
{
  static uint8_t want;
  static uint16_t spin;

  z80_outp(PORT_PAGE_B, PAGE_MAILBOX);
  z80_outp(PORT_CONTROL, 1);
  want = CMD_SEQ + 1;
  CARD_REGS[REG_CARD_ARG] = RESET_CONFIG;
  CARD_REGS[REG_CARD_CMD] = CARD_RESET;
  CARD_REGS[REG_CARD_SEQ] = want;
  for (spin = 1; spin && CMD_SEQ != want; spin++)
    ;
  z80_outp(PORT_CONTROL, 0);
}

// The game lobby, a 16K cartridge on TNFS: where CONFIG's L finds it
// (fujinet-config src/zxspectrum/mount_and_boot.c)
#define FUJI_HOST_SLOT_COUNT 8
#define LOBBY_DEVICE_SLOT    0
static const char lobbyHost[] = "apps.irata.online";
// The FujiNet reads a whole MAX_FILENAME_LEN buffer, not just the string
static const char lobbyPath[MAX_FILENAME_LEN] = "/zx-spectrum/lobby.rom";

static HostSlot slots[FUJI_HOST_SLOT_COUNT];

// Host names in either case (CONFIG's own slot says APPS.IRATA.ONLINE)
static bool sameHost(const char *left, const char *right)
{
  while (*left && *right)
  {
    if ((*left | 0x20) != (*right | 0x20))
      return false;
    left++;
    right++;
  }
  return *left == *right;
}

// The host slot that has the lobby's host, FUJI_HOST_SLOT_COUNT if none. The
// slot is used as found, never created: from CONFIG, L adds it.
static uint8_t findLobbyHost(void)
{
  static uint8_t slot;

  if (!fuji_get_host_slots(slots, FUJI_HOST_SLOT_COUNT))
    return FUJI_HOST_SLOT_COUNT;
  // Indexed, not stepped: sccz80 steps a HostSlot pointer by one byte
  for (slot = 0; slot < FUJI_HOST_SLOT_COUNT; slot++)
    if (sameHost((const char *)slots[slot], lobbyHost))
      break;
  return slot;
}

// The lobby, as CONFIG boots it: slot 1 is the lobby's cartridge, which the
// FujiNet sends to the card before it answers the mount, and the card resets
// the Spectrum into it. Back if any of that fails.
static void bootLobby(void)
{
  static uint8_t slot;
  static FujiUserRomProgress progress;

  slot = findLobbyHost();
  if (slot == FUJI_HOST_SLOT_COUNT)
    return;
  if (!fuji_mount_host_slot(slot)
      || !fuji_set_device_filename(FUJI_DISK_MODE_READ, slot, LOBBY_DEVICE_SLOT, (char *)lobbyPath)
      || !fuji_mount_disk_image(LOBBY_DEVICE_SLOT, FUJI_DISK_MODE_READ))
    return;
  if (fuji_user_rom_status(&progress) == FUJI_USER_ROM_READY)
    fuji_enable_user_rom();
}

// Back to the game lobby; without one, the card resets the Spectrum into CONFIG
void quit()
{
  drawStatusText("Loading the lobby..");
  bootLobby();
  drawStatusText("No lobby: back to CONFIG..");
  reset_to_config();
  drawStatusText("The FujiNet card did not answer");
}

#endif /* BUILD_ZXSPECTRUM */
