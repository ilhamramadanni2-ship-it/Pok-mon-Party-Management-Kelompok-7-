#ifndef SLL_H
#define SLL_H

#include "types.h"

// ============================================================================
// SINGLY LINKED LIST (SLL) - Manajemen PC Box (Bill's PC)
// ============================================================================

void initPCBox(PCBox& box);
void insertLastPCBox(PCBox& box, NodePokemon* node);
int countPCBox(const PCBox& box);
NodePokemon* detachFromPCBox(PCBox& box, int index);
void cleanupPCBox(PCBox& box);
void printPCBox(const PCBox& box);

#endif // SLL_H
