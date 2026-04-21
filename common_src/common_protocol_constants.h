#ifndef COMMON_PROTOCOL_CONSTANTS_H
#define COMMON_PROTOCOL_CONSTANTS_H

#include <cstdint>

// Mensajes cliente -> servidor
static const uint8_t MSG_REGISTER = 0x10;
static const uint8_t MSG_DEFEAT = 0x0A;

// Mensajes servidor -> cliente
static const uint8_t MSG_EVENT = 0x06;
static const uint8_t MSG_DEFEATED = 0x0C;
static const uint8_t MSG_SPAWNED = 0x0D;

// Códigos de NPCs
static const uint8_t NPC_ORC = 0x01;
static const uint8_t NPC_WOLF = 0x02;
static const uint8_t NPC_DRAGON = 0x03;
static const uint8_t NPC_SKELETON = 0x04;

#endif
