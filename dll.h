#ifndef DLL_H
#define DLL_H

#include "types.h"

// ============================================================================
// DOUBLY LINKED LIST (DLL) - Manajemen Party Pokemon (Maksimal 6 Slot)
// ============================================================================

void initParty(Party& party);
bool insertFirst(Party& party, NodePokemon* newNode);
bool insertLast(Party& party, NodePokemon* newNode);
bool deleteFirst(Party& party, NodePokemon*& outNode);
bool deleteLast(Party& party, NodePokemon*& outNode);
bool deleteAfter(Party& party, NodePokemon* prec, NodePokemon*& outNode);
bool swapNodes(Party& party, NodePokemon* nodeA, NodePokemon* nodeB);

NodePokemon* getNodeBySlot(const Party& party, int slot);
bool detachFromParty(Party& party, NodePokemon* target, NodePokemon*& outNode);
void cleanupParty(Party& party);

#endif // DLL_H
