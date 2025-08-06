#pragma once

#include <unordered_map>
#include <vector>
#include "Dot.h"

class Game;

static const int ROW_COLUMN_COUNT = 50;

class GridHash
{
public:
    GridHash(Game* aGame);
    ~GridHash();
 
    void AddDot(Dot* aDot);
 
    void RemoveDot(Dot* aDot);
 
    void Clear();
 
    std::vector<Dot*> GetNeighborsOfDot(Dot* aDot) const;

private:
    Game* game;

    int screenWidth;
    int screenHeight;

    int cellWidth;
    int cellHeight;
 
    std::unordered_map<int, std::vector<Dot*>> grid;
 
    int GetCellKey(const glm::vec2& position) const;
 
    std::vector<int> GetNeighborKeys(const glm::vec2& position) const;
};
