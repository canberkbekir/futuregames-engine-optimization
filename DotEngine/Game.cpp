// Game.cpp
#include "Game.h"
#include "DotRenderer.h"
#include "Dot.h"
#include <cstdlib>
#include "glm/glm.hpp"
#include <algorithm>
#include <iostream>

const size_t DotAmount = 2000;

Game::Game(DotRenderer* aRenderer)
    : renderer(aRenderer),
      grid(new GridHash(this))
{
    dots.reserve(DotAmount);
    for (size_t i = 0; i < DotAmount; i++) {
        SpawnDotAt(i);
    }

    if (!dots.empty()) {
        dots[0]->overriden = true;
        dots[0]->Radius = 10;
    }
}

Game::~Game() {
    CleanUp();
    for (auto* d : dots) delete d;
}

void Game::SpawnDotAt(size_t index) {
    if (index < dots.size() && dots[index]) {
        delete dots[index];
        dots[index] = nullptr;
    }

    Dot* d = new Dot({
        static_cast<float>(std::rand() % SCREEN_WIDTH),
        static_cast<float>(std::rand() % SCREEN_HEIGHT)
    }, 3);
    if (index < dots.size())
        dots[index] = d;
    else
        dots.push_back(d);
}

void Game::Update(double deltaTime) {
    toDestroy.clear();

    grid->Clear();
    for (Dot* d : dots) {
        if (d) grid->AddDot(d);
    }

    for (Dot* d : dots) {
        if (!d) continue;
        auto neighbors = grid->GetNeighborsOfDot(d);
        for (Dot* other : neighbors) {
            HandleCollision(d, other);
        }
    }

    //destroy & respawn
    if (!toDestroy.empty()) { 
        for (Dot* dead : toDestroy) {
            auto it = std::find(dots.begin(), dots.end(), dead);
            if (it != dots.end()) {
                size_t idx = std::distance(dots.begin(), it);
                SpawnDotAt(idx);
            }
        }
    }
 
    Render(deltaTime);
    DrawDebugGrid();
}

void Game::Render(double deltaTime) {
    for (Dot* d : dots) {
        if (d) d->Render(renderer, deltaTime);
    }
}

void Game::HandleCollision(Dot* d1, Dot* d2) {
    if (d1 == d2 || !d1 || !d2) return;

    float dist = glm::distance(d1->position, d2->position);
    float minDist = d1->Radius + d2->Radius;

    if (dist < minDist) { 
        glm::vec2 normal = glm::normalize(d2->position - d1->position);
        d1->velocity = glm::reflect(d1->velocity, normal);
        d2->velocity = glm::reflect(d2->velocity, -normal);
 
        float overlap1 = 1.5f * ((minDist + 1) - dist);
        float overlap2 = 1.5f * (minDist - dist);
        d1->position -= normal * overlap1;
        d2->position += normal * overlap2;
 
        d1->TakeDamage(1);
        d1->Radius++;

        if (d1->health <= 0) { 
            toDestroy.push_back(d1);
            ++totalDestroyed; 
        }
    }
}

int Game::GetAliveCount() const {
    int count = 0;
    for (auto* d : dots)
        if (d) ++count;
    return count;
}

int Game::GetTotalDestroyed() const {
    return totalDestroyed;
}

void Game::DrawDebugGrid() {
    if (!showGrid) return;

    int cellWidth  = SCREEN_WIDTH  / ROW_COLUMN_COUNT;
    int cellHeight = SCREEN_HEIGHT / ROW_COLUMN_COUNT;

    for (int r = 0; r < ROW_COLUMN_COUNT; ++r) {
        for (int c = 0; c < ROW_COLUMN_COUNT; ++c) {
            int x = c * cellWidth;
            int y = r * cellHeight;
            renderer->DrawRectOutline(x, y, cellWidth, cellHeight);
        }
    }
}

void Game::CleanUp() {
    delete grid;
    grid = nullptr;
}
