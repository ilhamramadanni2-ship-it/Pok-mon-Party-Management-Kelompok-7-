#ifndef MLL_H
#define MLL_H

#include "types.h"

// ============================================================================
// MULTI LINKED LIST (MLL) - Relasi Induk (NodePokemon) -> Anak (NodeMove SLL)
// ============================================================================

NodeMove* createNodeMove(const Move& m);
NodePokemon* createNodePokemon(const Pokemon& p);

void clearMoves(NodePokemon* pokemon);
void dealokasiPokemon(NodePokemon* node);

bool insertMove(NodePokemon* pokemon, const Move& newMove);
bool deleteMove(NodePokemon* pokemon, int idMove);
void printMoves(const NodePokemon* pokemon);

#endif // MLL_H
