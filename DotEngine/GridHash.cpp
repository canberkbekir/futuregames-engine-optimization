#include "GridHash.h" 
#include "Game.h" 
#include <algorithm> 
#include <iostream>

template <typename T>
T clamp(T val, T minVal, T maxVal)
{
    return std::max(minVal, std::min(val, maxVal));
}

GridHash::GridHash(Game* aGame)
{
    game = aGame;
    screenWidth = SCREEN_WIDTH;
    screenHeight = SCREEN_HEIGHT;

    cellWidth = screenWidth / ROW_COLUMN_COUNT;
    cellHeight = screenHeight / ROW_COLUMN_COUNT;
}

GridHash::~GridHash()
{
    Clear();
}


void GridHash::AddDot(Dot* aDot)
{
    int key = GetCellKey(aDot->position);
    grid[key].push_back(aDot);
}

void GridHash::RemoveDot(Dot* aDot)
{
    int key = GetCellKey(aDot->position);
    auto& cell = grid[key];

    cell.erase(std::remove(cell.begin(), cell.end(), aDot), cell.end());

    // Optional: clean up empty cells
    if (cell.empty()) {
        grid.erase(key);
    }
}

void GridHash::Clear()
{
    grid.clear();
}

std::vector<Dot*> GridHash::GetNeighborsOfDot(Dot* aDot) const
{
    std::vector<Dot*> neighbors;
    std::vector<int> keys = GetNeighborKeys(aDot->position);

    for (int key : keys)
    {
        auto it = grid.find(key);
        if (it != grid.end())
        {
            for (Dot* other : it->second)
            {
                if (other != aDot)
                    neighbors.push_back(other);
            }
        }
    }

    return neighbors;
}

int GridHash::GetCellKey(const glm::vec2& position) const
{
    int col = clamp(static_cast<int>(position.x / cellWidth), 0, ROW_COLUMN_COUNT - 1);
    int row = clamp(static_cast<int>(position.y / cellHeight), 0, ROW_COLUMN_COUNT - 1);
    return row * ROW_COLUMN_COUNT + col;
}

std::vector<int> GridHash::GetNeighborKeys(const glm::vec2& position) const
{
    std::vector<int> keys;

    int col = static_cast<int>(position.x / cellWidth);
    int row = static_cast<int>(position.y / cellHeight);

    for (int dy = -1; dy <= 1; dy++)
    {
        for (int dx = -1; dx <= 1; dx++)
        {
            int nRow = row + dy;
            int nCol = col + dx;

            if (nRow >= 0 && nRow < ROW_COLUMN_COUNT &&
                nCol >= 0 && nCol < ROW_COLUMN_COUNT)
            {
                int key = nRow * ROW_COLUMN_COUNT + nCol;
                keys.push_back(key);
            }
        }
    }

    return keys;
}