#include <array>
#include <cstdint>
#include <queue>
#include <raylib/raylib.h>

constexpr int squareSize = 25;

template <typename T, int Rows, int Cols> using GridArray = std::array<std::array<T, Cols>, Rows>;

struct Coord
{
    int x, y;

    Coord addTo(Coord b)
    {
        return {x + b.x, y + b.y};
    }

    Coord subFrom(Coord b)
    {
        return {x - b.x, y - b.y};
    }

    bool equals(Coord b)
    {
        return x == b.x && y == b.y;
    }
};

struct Node
{
    Coord coord;
    uint8_t val;
};

// north, south, east, west...
std::array<Coord, 4> Directions = {{{0, 1}, {0, -1}, {1, 0}, {-1, 0}}};

bool bfsFloodFill(std::queue<Node> &queue, GridArray<uint8_t, 10, 10> &grid, uint8_t oldVal, uint8_t newVal,
                  Coord &reticleCoords)
{
    if (oldVal == newVal || queue.empty())
        return true;

    auto cur = queue.front();
    queue.pop();

    if (cur.val == newVal)
        return true;

    grid[cur.coord.x][cur.coord.y] = newVal;

    const int sx = grid.size();
    const int sy = grid[0].size();

    reticleCoords = cur.coord;

    for (int i = 0; i < 4; i++)
    {
        const auto dxdy = Directions[i];
        Coord coords = cur.coord.addTo(dxdy);

        // bounds check!
        if (coords.x >= sx || coords.x < 0 || coords.y >= sy || coords.y < 0)
            continue;

        if (coords.equals(cur.coord))
            continue;

        const auto neighbor = grid[coords.x][coords.y];
        if (neighbor == oldVal)
        {
            grid[coords.x][coords.y] = newVal;
            queue.push({coords, neighbor});
        }
    }

    return queue.empty();
}

Color getDrawColor(uint8_t c)
{
    switch (c)
    {
    case 0:
        return BLACK;
    case 1:
        return BLUE;
    case 2:
        return GREEN;
    }
}

int main()
{
    SetTraceLogLevel(LOG_DEBUG);
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);
    InitWindow(1027, 768, "Brad Davis -- BFS floodfill example");
    if (!IsWindowReady())
    {
        TraceLog(LOG_ERROR, "Window failed to initialize");
        return -1;
    }

    auto grid = GridArray<uint8_t, 10, 10>{{
        {0, 0, 1, 0, 0, 0, 0, 0, 0, 0},
        {0, 1, 0, 1, 0, 0, 0, 0, 0, 0},
        {0, 0, 1, 1, 0, 0, 1, 0, 0, 0},
        {0, 0, 0, 1, 0, 0, 1, 0, 0, 0},
        {0, 0, 0, 1, 0, 1, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 1, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0, 1, 1, 1, 1},
        {0, 0, 0, 0, 0, 0, 0, 0, 1, 1},
    }};

    std::queue<Node> queue;

    int startPos = 50;
    float deltaT = 0;

    bool done = false;
    bool keypressed = false;

    Coord reticleCoords{0, 0};

    // seed the queue
    queue.push({{0, 0}, grid[0][0]});

    while (!WindowShouldClose())
    {
        deltaT += GetFrameTime();

        BeginDrawing();
        ClearBackground(DARKGRAY);

        // draw grid each frame
        for (unsigned int x = 0; x < grid.size(); x++)
        {
            for (unsigned int y = 0; y < grid[0].size(); y++)
            {
                auto value = grid[x][y];
                DrawRectangle(startPos + x + (x * squareSize), startPos + y + (y * squareSize), squareSize, squareSize,
                              getDrawColor(value));
            }
        }

        DrawRectangleLines(startPos + reticleCoords.x + (reticleCoords.x * squareSize),
                           startPos + reticleCoords.y + (reticleCoords.y * squareSize), squareSize, squareSize, WHITE);

        if (deltaT >= 0.10f)
        {
            deltaT = 0.0f;
            done = bfsFloodFill(queue, grid, 0, 2, reticleCoords);
        }

        DrawFPS(0, 0);
        DrawText("BFS Flood Fill Algorithm step dt = 0.1s", 100, 0, 20, WHITE);

        if (done)
        {
            DrawText("Done! Escape exits", 0, 25, 20, WHITE);
        }

        EndDrawing();
    }
}
