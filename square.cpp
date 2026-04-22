// Tetris.cpp - 俄罗斯方块游戏
#include "Creatworld.hpp"

using namespace creatworld;

// ==================== 辅助宏定义 ====================
// 避免与 Windows 头文件中的 min/max 宏冲突
inline int clamp_min(int val, int min_val) {
    return val < min_val ? min_val : val;
}

inline int clamp_max(int val, int max_val) {
    return val > max_val ? max_val : val;
}

// ==================== 游戏常量 ====================
const int GRID_WIDTH = 10;      // 游戏区域宽度（格子数）
const int GRID_HEIGHT = 20;     // 游戏区域高度（格子数）
const int CELL_SIZE = 30;       // 每个格子的像素大小
const int PREVIEW_SIZE = 4;     // 预览区域大小

// 游戏区域位置
const int GAME_X = 250;
const int GAME_Y = 80;

// 预览区域位置
const int PREVIEW_X = 580;
const int PREVIEW_Y = 120;

// ==================== 方块定义 ====================
// 7种俄罗斯方块的形状（4x4网格）
// 每种方块有4个旋转状态
// 定义参考：https://tetris.wiki/Tetromino

// I型方块（青色）
const int TETROMINO_I[4][4][4] = {
    {{0,0,0,0},
     {1,1,1,1},
     {0,0,0,0},
     {0,0,0,0}},
    
    {{0,0,1,0},
     {0,0,1,0},
     {0,0,1,0},
     {0,0,1,0}},
    
    {{0,0,0,0},
     {0,0,0,0},
     {1,1,1,1},
     {0,0,0,0}},
    
    {{0,1,0,0},
     {0,1,0,0},
     {0,1,0,0},
     {0,1,0,0}}
};

// O型方块（黄色）
const int TETROMINO_O[4][4][4] = {
    {{0,0,0,0},
     {0,1,1,0},
     {0,1,1,0},
     {0,0,0,0}},
    
    {{0,0,0,0},
     {0,1,1,0},
     {0,1,1,0},
     {0,0,0,0}},
    
    {{0,0,0,0},
     {0,1,1,0},
     {0,1,1,0},
     {0,0,0,0}},
    
    {{0,0,0,0},
     {0,1,1,0},
     {0,1,1,0},
     {0,0,0,0}}
};

// T型方块（紫色）
const int TETROMINO_T[4][4][4] = {
    {{0,0,0,0},
     {0,1,1,1},
     {0,0,1,0},
     {0,0,0,0}},
    
    {{0,0,1,0},
     {0,1,1,0},
     {0,0,1,0},
     {0,0,0,0}},
    
    {{0,0,0,0},
     {0,0,1,0},
     {0,1,1,1},
     {0,0,0,0}},
    
    {{0,0,1,0},
     {0,0,1,1},
     {0,0,1,0},
     {0,0,0,0}}
};

// S型方块（绿色）
const int TETROMINO_S[4][4][4] = {
    {{0,0,0,0},
     {0,0,1,1},
     {0,1,1,0},
     {0,0,0,0}},
    
    {{0,0,1,0},
     {0,0,1,1},
     {0,0,0,1},
     {0,0,0,0}},
    
    {{0,0,0,0},
     {0,0,1,1},
     {0,1,1,0},
     {0,0,0,0}},
    
    {{0,1,0,0},
     {0,1,1,0},
     {0,0,1,0},
     {0,0,0,0}}
};

// Z型方块（红色）
const int TETROMINO_Z[4][4][4] = {
    {{0,0,0,0},
     {0,1,1,0},
     {0,0,1,1},
     {0,0,0,0}},
    
    {{0,0,0,1},
     {0,0,1,1},
     {0,0,1,0},
     {0,0,0,0}},
    
    {{0,0,0,0},
     {0,1,1,0},
     {0,0,1,1},
     {0,0,0,0}},
    
    {{0,0,1,0},
     {0,1,1,0},
     {0,1,0,0},
     {0,0,0,0}}
};

// J型方块（蓝色）
const int TETROMINO_J[4][4][4] = {
    {{0,0,0,0},
     {0,1,0,0},
     {0,1,1,1},
     {0,0,0,0}},
    
    {{0,0,1,1},
     {0,0,1,0},
     {0,0,1,0},
     {0,0,0,0}},
    
    {{0,0,0,0},
     {0,1,1,1},
     {0,0,0,1},
     {0,0,0,0}},
    
    {{0,0,1,0},
     {0,0,1,0},
     {0,1,1,0},
     {0,0,0,0}}
};

// L型方块（橙色）
const int TETROMINO_L[4][4][4] = {
    {{0,0,0,0},
     {0,0,0,1},
     {0,1,1,1},
     {0,0,0,0}},
    
    {{0,0,1,0},
     {0,0,1,0},
     {0,0,1,1},
     {0,0,0,0}},
    
    {{0,0,0,0},
     {0,1,1,1},
     {0,1,0,0},
     {0,0,0,0}},
    
    {{0,1,1,0},
     {0,0,1,0},
     {0,0,1,0},
     {0,0,0,0}}
};

// 方块类型枚举
enum TetrominoType {
    TYPE_I = 0,
    TYPE_O,
    TYPE_T,
    TYPE_S,
    TYPE_Z,
    TYPE_J,
    TYPE_L,
    TYPE_COUNT  // 总共7种
};

// 方块颜色定义
const color TETROMINO_COLORS[TYPE_COUNT] = {
    color(0, 255, 255),    // I - 青色
    color(255, 255, 0),    // O - 黄色
    color(128, 0, 128),    // T - 紫色
    color(0, 255, 0),      // S - 绿色
    color(255, 0, 0),      // Z - 红色
    color(0, 0, 255),      // J - 蓝色
    color(255, 165, 0)     // L - 橙色
};

// 获取方块形状数据的辅助函数
inline const int (*get_tetromino_shape(TetrominoType type, int rotation))[4] {
    switch (type) {
        case TYPE_I: return TETROMINO_I[rotation];
        case TYPE_O: return TETROMINO_O[rotation];
        case TYPE_T: return TETROMINO_T[rotation];
        case TYPE_S: return TETROMINO_S[rotation];
        case TYPE_Z: return TETROMINO_Z[rotation];
        case TYPE_J: return TETROMINO_J[rotation];
        case TYPE_L: return TETROMINO_L[rotation];
        default: return TETROMINO_O[0];
    }
}

// ==================== 游戏网格类 ====================
// 管理游戏区域的方块状态
class GameGrid {
private:
    // 网格数据：存储每个格子的颜色索引
    // -1 表示空格子，0-6 表示方块类型索引
    int grid[GRID_HEIGHT][GRID_WIDTH];
    
public:
    GameGrid() {
        clear();
    }
    
    // 清空整个网格
    void clear() {
        for (int y = 0; y < GRID_HEIGHT; y++) {
            for (int x = 0; x < GRID_WIDTH; x++) {
                grid[y][x] = -1;  // -1 表示空
            }
        }
    }
    
    // 获取指定位置的值
    int get(int x, int y) const {
        if (x < 0 || x >= GRID_WIDTH || y < 0 || y >= GRID_HEIGHT) {
            return -2;  // 越界返回-2
        }
        return grid[y][x];
    }
    
    // 设置指定位置的值
    void set(int x, int y, int value) {
        if (x >= 0 && x < GRID_WIDTH && y >= 0 && y < GRID_HEIGHT) {
            grid[y][x] = value;
        }
    }
    
    // 检查指定行是否已满
    bool is_row_full(int row) const {
        for (int x = 0; x < GRID_WIDTH; x++) {
            if (grid[row][x] == -1) {
                return false;
            }
        }
        return true;
    }
    
    // 清除指定行
    void clear_row(int row) {
        for (int x = 0; x < GRID_WIDTH; x++) {
            grid[row][x] = -1;
        }
    }
    
    // 将指定行及其上方的所有行向下移动一行
    void move_rows_down(int start_row) {
        for (int y = start_row; y > 0; y--) {
            for (int x = 0; x < GRID_WIDTH; x++) {
                grid[y][x] = grid[y-1][x];
            }
        }
        // 最上面一行清空
        for (int x = 0; x < GRID_WIDTH; x++) {
            grid[0][x] = -1;
        }
    }
    
    // 检测并消除所有满行，返回消除的行数
    int check_and_clear_lines() {
        int lines_cleared = 0;
        
        // 从下往上检查每一行
        for (int y = GRID_HEIGHT - 1; y >= 0; y--) {
            if (is_row_full(y)) {
                clear_row(y);
                move_rows_down(y);
                lines_cleared++;
                // 因为行向下移动了，需要重新检查当前行
                y++;
            }
        }
        
        return lines_cleared;
    }
};

// ==================== 方块类 ====================
// 管理当前活动方块的状态
class Tetromino {
private:
    TetrominoType type;      // 方块类型
    int rotation;             // 当前旋转状态（0-3）
    int posX;                 // X位置（格子坐标）
    int posY;                 // Y位置（格子坐标）
    
public:
    Tetromino() : type(TYPE_O), rotation(0), posX(3), posY(0) {}
    
    Tetromino(TetrominoType t) : type(t), rotation(0), posX(3), posY(0) {}
    
    // 获取方块类型
    TetrominoType get_type() const { return type; }
    
    // 获取旋转状态
    int get_rotation() const { return rotation; }
    
    // 获取位置
    int get_x() const { return posX; }
    int get_y() const { return posY; }
    
    // 设置位置
    void set_position(int x, int y) {
        posX = x;
        posY = y;
    }
    
    // 获取颜色
    color get_color() const {
        return TETROMINO_COLORS[type];
    }
    
    // 检查方块在指定位置和旋转状态下是否与网格碰撞
    // 返回 true 表示碰撞（不能放置）
    bool check_collision(const GameGrid& grid, int offsetX = 0, int offsetY = 0, int rotOffset = 0) const {
        int testRotation = (rotation + rotOffset + 4) % 4;
        
        // 获取测试用的形状数据
        const int (*testShape)[4] = get_tetromino_shape(type, testRotation);
        
        // 检查每个格子
        for (int y = 0; y < 4; y++) {
            for (int x = 0; x < 4; x++) {
                if (testShape[y][x] == 1) {
                    int worldX = posX + x + offsetX;
                    int worldY = posY + y + offsetY;
                    
                    // 检查边界
                    if (worldX < 0 || worldX >= GRID_WIDTH) {
                        return true;  // 左右边界碰撞
                    }
                    if (worldY >= GRID_HEIGHT) {
                        return true;  // 底部碰撞
                    }
                    
                    // 检查与已落下方块的碰撞（顶部越界不算碰撞，允许部分在屏幕外）
                    if (worldY >= 0 && grid.get(worldX, worldY) != -1) {
                        return true;
                    }
                }
            }
        }
        
        return false;  // 没有碰撞
    }
    
    // 尝试移动
    // 返回 true 表示移动成功
    bool try_move(const GameGrid& grid, int dx, int dy) {
        if (!check_collision(grid, dx, dy)) {
            posX += dx;
            posY += dy;
            return true;
        }
        return false;
    }
    
    // 尝试旋转
    // 返回 true 表示旋转成功
    bool try_rotate(const GameGrid& grid) {
        if (!check_collision(grid, 0, 0, 1)) {
            rotation = (rotation + 1) % 4;
            return true;
        }
        
        // 尝试墙踢（Wall Kick）：如果旋转失败，尝试左右移动一点
        // 这是现代俄罗斯方块的标准行为
        if (!check_collision(grid, -1, 0, 1)) {
            posX -= 1;
            rotation = (rotation + 1) % 4;
            return true;
        }
        if (!check_collision(grid, 1, 0, 1)) {
            posX += 1;
            rotation = (rotation + 1) % 4;
            return true;
        }
        if (!check_collision(grid, -2, 0, 1)) {
            posX -= 2;
            rotation = (rotation + 1) % 4;
            return true;
        }
        if (!check_collision(grid, 2, 0, 1)) {
            posX += 2;
            rotation = (rotation + 1) % 4;
            return true;
        }
        
        return false;  // 旋转失败
    }
    
    // 将方块固定到网格中
    void lock_to_grid(GameGrid& grid) const {
        const int (*shape)[4] = get_tetromino_shape(type, rotation);
        
        for (int y = 0; y < 4; y++) {
            for (int x = 0; x < 4; x++) {
                if (shape[y][x] == 1) {
                    int worldX = posX + x;
                    int worldY = posY + y;
                    
                    // 只有在网格内的格子才写入
                    if (worldX >= 0 && worldX < GRID_WIDTH && 
                        worldY >= 0 && worldY < GRID_HEIGHT) {
                        grid.set(worldX, worldY, type);
                    }
                }
            }
        }
    }
    
    // 硬降：直接落到最底部
    void hard_drop(const GameGrid& grid) {
        while (try_move(grid, 0, 1)) {
            // 继续下落
        }
    }
    
    // 获取幽灵方块（预览落点）的Y位置
    int get_ghost_y(const GameGrid& grid) const {
        int ghostY = posY;
        while (!check_collision(grid, 0, ghostY - posY + 1)) {
            ghostY++;
        }
        return ghostY;
    }
    
    // 绘制方块（用于游戏区域）
    void draw(HDC hdc, int baseX, int baseY) const {
        const int (*shape)[4] = get_tetromino_shape(type, rotation);
        color c = get_color();
        
        for (int y = 0; y < 4; y++) {
            for (int x = 0; x < 4; x++) {
                if (shape[y][x] == 1) {
                    int screenX = baseX + (posX + x) * CELL_SIZE;
                    int screenY = baseY + (posY + y) * CELL_SIZE;
                    
                    // 只绘制在游戏区域内的部分
                    if (screenY >= baseY - CELL_SIZE) {  // 允许顶部有一行在屏幕外
                        draw_cell(hdc, screenX, screenY, c);
                    }
                }
            }
        }
    }
    
    // 绘制幽灵方块
    void draw_ghost(HDC hdc, int baseX, int baseY, const GameGrid& grid) const {
        int ghostY = get_ghost_y(grid);
        if (ghostY == posY) return;  // 已经在底部了
        
        const int (*shape)[4] = get_tetromino_shape(type, rotation);
        color c = get_color();
        
        for (int y = 0; y < 4; y++) {
            for (int x = 0; x < 4; x++) {
                if (shape[y][x] == 1) {
                    int screenX = baseX + (posX + x) * CELL_SIZE;
                    int screenY = baseY + (ghostY + y) * CELL_SIZE;
                    
                    if (screenY >= baseY) {
                        draw_cell_outline(hdc, screenX, screenY, c);
                    }
                }
            }
        }
    }
    
    // 绘制预览方块
    void draw_preview(HDC hdc, int baseX, int baseY) const {
        const int (*shape)[4] = get_tetromino_shape(type, rotation);
        color c = get_color();
        
        // 预览区域的格子稍微小一点
        const int PREVIEW_CELL = 25;
        
        // 计算居中偏移
        int offsetX = 0, offsetY = 0;
        if (type == TYPE_I) {
            offsetX = -PREVIEW_CELL / 2;
            offsetY = PREVIEW_CELL / 2;
        } else if (type == TYPE_O) {
            offsetX = PREVIEW_CELL / 2;
            offsetY = PREVIEW_CELL / 2;
        }
        
        for (int y = 0; y < 4; y++) {
            for (int x = 0; x < 4; x++) {
                if (shape[y][x] == 1) {
                    int screenX = baseX + x * PREVIEW_CELL + offsetX;
                    int screenY = baseY + y * PREVIEW_CELL + offsetY;
                    draw_cell_preview(hdc, screenX, screenY, c, PREVIEW_CELL);
                }
            }
        }
    }
    
private:
    // 绘制单个格子（带3D效果）
    void draw_cell(HDC hdc, int x, int y, const color& c) const {
        // 背景（深色）
        RECT r = {x + 1, y + 1, x + CELL_SIZE - 1, y + CELL_SIZE - 1};
        HBRUSH brush = CreateSolidBrush(c.to_rgb());
        FillRect(hdc, &r, brush);
        DeleteObject(brush);
        
        // 计算高光颜色（限制在 0-255 范围内）
        int lr = clamp_max(c.r + 60, 255);
        int lg = clamp_max(c.g + 60, 255);
        int lb = clamp_max(c.b + 60, 255);
        
        // 顶部和左边高光
        HPEN lightPen = CreatePen(PS_SOLID, 1, RGB(lr, lg, lb));
        HPEN oldPen = (HPEN)SelectObject(hdc, lightPen);
        
        MoveToEx(hdc, x + 1, y + CELL_SIZE - 2, NULL);
        LineTo(hdc, x + 1, y + 1);
        LineTo(hdc, x + CELL_SIZE - 2, y + 1);
        
        // 计算阴影颜色
        int dr = clamp_min(c.r - 60, 0);
        int dg = clamp_min(c.g - 60, 0);
        int db = clamp_min(c.b - 60, 0);
        
        // 底部和右边阴影
        HPEN darkPen = CreatePen(PS_SOLID, 1, RGB(dr, dg, db));
        SelectObject(hdc, darkPen);
        
        MoveToEx(hdc, x + CELL_SIZE - 2, y + 1, NULL);
        LineTo(hdc, x + CELL_SIZE - 2, y + CELL_SIZE - 2);
        LineTo(hdc, x + 1, y + CELL_SIZE - 2);
        
        SelectObject(hdc, oldPen);
        DeleteObject(lightPen);
        DeleteObject(darkPen);
    }
    
    // 绘制格子轮廓（幽灵方块）
    void draw_cell_outline(HDC hdc, int x, int y, const color& c) const {
        HPEN pen = CreatePen(PS_SOLID, 1, c.to_rgb());
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        
        Rectangle(hdc, x + 1, y + 1, x + CELL_SIZE - 1, y + CELL_SIZE - 1);
        
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(pen);
    }
    
    // 绘制预览格子
    void draw_cell_preview(HDC hdc, int x, int y, const color& c, int size) const {
        RECT r = {x + 1, y + 1, x + size - 1, y + size - 1};
        HBRUSH brush = CreateSolidBrush(c.to_rgb());
        FillRect(hdc, &r, brush);
        DeleteObject(brush);
        
        // 计算阴影颜色
        int dr = clamp_min(c.r - 40, 0);
        int dg = clamp_min(c.g - 40, 0);
        int db = clamp_min(c.b - 40, 0);
        
        // 简单的边框
        HPEN pen = CreatePen(PS_SOLID, 1, RGB(dr, dg, db));
        HPEN oldPen = (HPEN)SelectObject(hdc, pen);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        
        Rectangle(hdc, x + 1, y + 1, x + size - 1, y + size - 1);
        
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(pen);
    }
};

// ==================== 游戏背景类 ====================
class GameBackground : public game_object {
public:
    void draw(HDC hdc) override {
        // 游戏区域背景
        RECT bg = {
            GAME_X - 3, 
            GAME_Y - 3, 
            GAME_X + GRID_WIDTH * CELL_SIZE + 3, 
            GAME_Y + GRID_HEIGHT * CELL_SIZE + 3
        };
        HBRUSH bgBrush = CreateSolidBrush(RGB(20, 20, 30));
        FillRect(hdc, &bg, bgBrush);
        DeleteObject(bgBrush);
        
        // 游戏区域边框
        HPEN borderPen = CreatePen(PS_SOLID, 3, RGB(100, 100, 150));
        HPEN oldPen = (HPEN)SelectObject(hdc, borderPen);
        HBRUSH oldBrush = (HBRUSH)SelectObject(hdc, GetStockObject(NULL_BRUSH));
        
        Rectangle(hdc, GAME_X - 3, GAME_Y - 3, 
                  GAME_X + GRID_WIDTH * CELL_SIZE + 3, 
                  GAME_Y + GRID_HEIGHT * CELL_SIZE + 3);
        
        SelectObject(hdc, oldBrush);
        SelectObject(hdc, oldPen);
        DeleteObject(borderPen);
        
        // 网格线（浅色）
        HPEN gridPen = CreatePen(PS_SOLID, 1, RGB(40, 40, 50));
        SelectObject(hdc, gridPen);
        
        // 垂直线
        for (int x = 0; x <= GRID_WIDTH; x++) {
            int screenX = GAME_X + x * CELL_SIZE;
            MoveToEx(hdc, screenX, GAME_Y, NULL);
            LineTo(hdc, screenX, GAME_Y + GRID_HEIGHT * CELL_SIZE);
        }
        
        // 水平线
        for (int y = 0; y <= GRID_HEIGHT; y++) {
            int screenY = GAME_Y + y * CELL_SIZE;
            MoveToEx(hdc, GAME_X, screenY, NULL);
            LineTo(hdc, GAME_X + GRID_WIDTH * CELL_SIZE, screenY);
        }
        
        DeleteObject(gridPen);
        
        // 预览区域背景
        RECT previewBg = {
            PREVIEW_X - 10,
            PREVIEW_Y - 10,
            PREVIEW_X + 4 * 25 + 10,
            PREVIEW_Y + 4 * 25 + 10
        };
        HBRUSH previewBrush = CreateSolidBrush(RGB(30, 30, 40));
        FillRect(hdc, &previewBg, previewBrush);
        DeleteObject(previewBrush);
        
        // 预览区域边框
        HPEN previewBorder = CreatePen(PS_SOLID, 2, RGB(80, 80, 100));
        SelectObject(hdc, previewBorder);
        SelectObject(hdc, GetStockObject(NULL_BRUSH));
        Rectangle(hdc, PREVIEW_X - 10, PREVIEW_Y - 10,
                  PREVIEW_X + 4 * 25 + 10, PREVIEW_Y + 4 * 25 + 10);
        DeleteObject(previewBorder);
    }
};

// ==================== 游戏场景类 ====================
class TetrisScene : public scene {
private:
    GameGrid grid;                    // 游戏网格
    Tetromino currentPiece;           // 当前方块
    TetrominoType nextPiece;          // 下一个方块
    TetrominoType holdPiece;          // 暂存方块
    bool hasHeld;                      // 是否已暂存（每回合只能暂存一次）
    
    int score;                        // 分数
    int level;                        // 等级
    int linesCleared;                 // 消除的行数
    
    float fallTimer;                  // 下落计时器
    float fallSpeed;                  // 下落速度（秒/格）
    float lockDelay;                  // 锁定延迟计时器
    float lockDelayTime;              // 锁定延迟时间
    
    bool gameOver;                    // 游戏结束标志
    bool isPaused;                    // 暂停标志
    
public:
    TetrisScene() : scene("TetrisScene") {
        score = 0;
        level = 1;
        linesCleared = 0;
        
        fallTimer = 0.0f;
        fallSpeed = 1.0f;  // 初始速度：1秒下落一格
        lockDelay = 0.0f;
        lockDelayTime = 0.5f;  // 0.5秒锁定延迟
        
        gameOver = false;
        isPaused = false;
        
        holdPiece = TYPE_COUNT;  // TYPE_COUNT 表示空
        hasHeld = false;
        
        // 随机生成第一个和下一个方块
        srand(GetTickCount());
        nextPiece = (TetrominoType)(rand() % TYPE_COUNT);
        spawn_new_piece();
    }
    
    // 生成新方块
    void spawn_new_piece() {
        // 使用下一个方块
        TetrominoType newType = nextPiece;
        currentPiece = Tetromino(newType);
        
        // 生成新的下一个方块
        nextPiece = (TetrominoType)(rand() % TYPE_COUNT);
        
        // 重置暂存状态
        hasHeld = false;
        
        // 检查是否能放置（如果不能，游戏结束）
        if (currentPiece.check_collision(grid)) {
            game_over();
        }
    }
    
    // 暂存方块
    void hold_current_piece() {
        if (hasHeld) return;  // 每回合只能暂存一次
        
        TetrominoType currentType = currentPiece.get_type();
        
        if (holdPiece == TYPE_COUNT) {
            // 暂存区为空，直接放入并生成新方块
            holdPiece = currentType;
            spawn_new_piece();
        } else {
            // 暂存区有方块，交换
            currentPiece = Tetromino(holdPiece);
            holdPiece = currentType;
        }
        
        hasHeld = true;
    }
    
    // 进入场景时调用
    void on_enter() override {
        // 添加背景对象
        add_object(new GameBackground());
    }
    
    // 游戏结束
    void game_over() {
        gameOver = true;
    }
    
    // 重新开始
    void restart() {
        grid.clear();
        score = 0;
        level = 1;
        linesCleared = 0;
        fallSpeed = 1.0f;
        fallTimer = 0.0f;
        lockDelay = 0.0f;
        gameOver = false;
        isPaused = false;
        holdPiece = TYPE_COUNT;
        hasHeld = false;
        
        nextPiece = (TetrominoType)(rand() % TYPE_COUNT);
        spawn_new_piece();
    }
    
    // 根据消除的行数计算分数
    // 参考：https://tetris.wiki/Scoring
    int calculate_score(int lines) {
        switch (lines) {
            case 1: return 100 * level;
            case 2: return 300 * level;
            case 3: return 500 * level;
            case 4: return 800 * level;  // 四行消除（Tetris）
            default: return 0;
        }
    }
    
    // 锁定当前方块
    void lock_piece() {
        // 将方块固定到网格
        currentPiece.lock_to_grid(grid);
        
        // 检查消除
        int lines = grid.check_and_clear_lines();
        if (lines > 0) {
            linesCleared += lines;
            score += calculate_score(lines);
            
            // 每消除10行升级
            int newLevel = (linesCleared / 10) + 1;
            if (newLevel > level) {
                level = newLevel;
                // 速度提升：等级越高，下落越快
                // 参考：https://tetris.wiki/Tetris_Guideline
                fallSpeed = pow(0.8f - ((level - 1) * 0.007f), level - 1);
                if (fallSpeed < 0.05f) fallSpeed = 0.05f;  // 最小速度
            }
        }
        
        // 生成新方块
        spawn_new_piece();
        lockDelay = 0.0f;
    }
    
    // 更新函数
    void on_update(float dt) override {
        if (gameOver) {
            // 游戏结束，等待按 R 键重新开始
            if (g_engine->is_key_just_pressed('R')) {
                restart();
            }
            return;
        }
        
        if (isPaused) {
            // 暂停状态，按 P 键继续
            if (g_engine->is_key_just_pressed('P')) {
                isPaused = false;
            }
            return;
        }
        
        // 处理输入
        handle_input();
        
        // 自动下落逻辑
        fallTimer += dt;
        
        // 检查是否可以继续下落
        bool canFall = !currentPiece.check_collision(grid, 0, 1);
        
        if (canFall) {
            lockDelay = 0.0f;  // 可以下落，重置锁定延迟
            
            if (fallTimer >= fallSpeed) {
                fallTimer = 0.0f;
                currentPiece.try_move(grid, 0, 1);
            }
        } else {
            // 不能下落，开始锁定延迟计时
            lockDelay += dt;
            if (lockDelay >= lockDelayTime) {
                lock_piece();
            }
        }
    }
    
    // 处理输入
    void handle_input() {
        // 左移
        if (g_engine->is_key_just_pressed(VK_LEFT)) {
            if (currentPiece.try_move(grid, -1, 0)) {
                lockDelay = 0.0f;  // 移动后重置锁定延迟
            }
        }
        
        // 右移
        if (g_engine->is_key_just_pressed(VK_RIGHT)) {
            if (currentPiece.try_move(grid, 1, 0)) {
                lockDelay = 0.0f;
            }
        }
        
        // 旋转（上键）
        if (g_engine->is_key_just_pressed(VK_UP)) {
            if (currentPiece.try_rotate(grid)) {
                lockDelay = 0.0f;
            }
        }
        
        // 加速下落（下键 - 软降）
        if (g_engine->is_key_just_pressed(VK_DOWN)) {
            if (currentPiece.try_move(grid, 0, 1)) {
                score += 1;  // 软降每行+1分
                lockDelay = 0.0f;
            }
        }
        
        // 持续按住下键加速
        if (g_engine->is_key_pressed(VK_DOWN)) {
            // 缩短下落时间
            if (fallTimer >= fallSpeed * 0.1f) {
                if (currentPiece.try_move(grid, 0, 1)) {
                    score += 1;
                    fallTimer = 0.0f;
                    lockDelay = 0.0f;
                }
            }
        }
        
        // 空格 - 硬降
        if (g_engine->is_key_just_pressed(VK_SPACE)) {
            // 计算硬降的距离
            int startY = currentPiece.get_y();
            currentPiece.hard_drop(grid);
            int endY = currentPiece.get_y();
            
            // 硬降每行+2分
            score += (endY - startY) * 2;
            
            // 立即锁定
            lock_piece();
        }
        
        // C键 - 暂存
        if (g_engine->is_key_just_pressed('C')) {
            hold_current_piece();
        }
        
        // P键 - 暂停
        if (g_engine->is_key_just_pressed('P')) {
            isPaused = true;
        }
    }
    
    // 绘制函数
    void on_draw(HDC hdc) override {
        // 绘制已固定的方块
        draw_grid(hdc);
        
        // 绘制幽灵方块
        currentPiece.draw_ghost(hdc, GAME_X, GAME_Y, grid);
        
        // 绘制当前方块
        currentPiece.draw(hdc, GAME_X, GAME_Y);
        
        // 绘制UI
        draw_ui(hdc);
    }
    
    // 绘制已固定的方块
    void draw_grid(HDC hdc) {
        for (int y = 0; y < GRID_HEIGHT; y++) {
            for (int x = 0; x < GRID_WIDTH; x++) {
                int value = grid.get(x, y);
                if (value != -1) {
                    color c = TETROMINO_COLORS[value];
                    int screenX = GAME_X + x * CELL_SIZE;
                    int screenY = GAME_Y + y * CELL_SIZE;
                    draw_grid_cell(hdc, screenX, screenY, c);
                }
            }
        }
    }
    
    // 绘制UI
    void draw_ui(HDC hdc) {
        SetBkMode(hdc, TRANSPARENT);
        
        // 标题
        SetTextColor(hdc, RGB(255, 255, 255));
        TextOutA(hdc, GAME_X, 30, "TETRIS", 6);
        
        // 分数区域
        int infoX = PREVIEW_X - 20;
        int infoY = PREVIEW_Y + 130;
        
        SetTextColor(hdc, RGB(200, 200, 200));
        TextOutA(hdc, infoX, infoY, "NEXT", 4);
        
        // 绘制下一个方块
        Tetromino nextTetromino(nextPiece);
        nextTetromino.draw_preview(hdc, PREVIEW_X, PREVIEW_Y);
        
        // 分数
        char buf[64];
        infoY += 60;
        
        SetTextColor(hdc, RGB(255, 255, 0));
        sprintf(buf, "SCORE: %d", score);
        TextOutA(hdc, infoX, infoY, buf, strlen(buf));
        
        infoY += 25;
        SetTextColor(hdc, RGB(0, 255, 255));
        sprintf(buf, "LEVEL: %d", level);
        TextOutA(hdc, infoX, infoY, buf, strlen(buf));
        
        infoY += 25;
        SetTextColor(hdc, RGB(255, 165, 0));
        sprintf(buf, "LINES: %d", linesCleared);
        TextOutA(hdc, infoX, infoY, buf, strlen(buf));
        
        // 暂存区域
        infoY += 50;
        SetTextColor(hdc, RGB(200, 200, 200));
        TextOutA(hdc, infoX, infoY, "HOLD (C)", 9);
        
        if (holdPiece != TYPE_COUNT) {
            Tetromino holdTetromino(holdPiece);
            holdTetromino.draw_preview(hdc, infoX, infoY + 20);
        }
        
        // 操作提示
        int helpX = 50;
        int helpY = GAME_Y + 50;
        
        SetTextColor(hdc, RGB(150, 150, 150));
        TextOutA(hdc, helpX, helpY, "CONTROLS", 8);
        
        helpY += 25;
        TextOutA(hdc, helpX, helpY, "<- -> : Move", 12);
        helpY += 20;
        TextOutA(hdc, helpX, helpY, "Up   : Rotate", 13);
        helpY += 20;
        TextOutA(hdc, helpX, helpY, "Down : Soft Drop", 16);
        helpY += 20;
        TextOutA(hdc, helpX, helpY, "Space: Hard Drop", 16);
        helpY += 20;
        TextOutA(hdc, helpX, helpY, "C    : Hold", 11);
        helpY += 20;
        TextOutA(hdc, helpX, helpY, "P    : Pause", 12);
        helpY += 20;
        TextOutA(hdc, helpX, helpY, "R    : Restart", 14);
        
        // 游戏结束提示
        if (gameOver) {
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(255, 0, 0));
            
            int centerX = g_engine->get_screen_width() / 2;
            int centerY = g_engine->get_screen_height() / 2;
            
            TextOutA(hdc, centerX - 40, centerY - 30, "GAME OVER", 9);
            
            SetTextColor(hdc, RGB(255, 255, 255));
            TextOutA(hdc, centerX - 60, centerY + 10, "PRESS R TO RESTART", 18);
            
            sprintf(buf, "FINAL SCORE: %d", score);
            SetTextColor(hdc, RGB(255, 255, 0));
            TextOutA(hdc, centerX - 60, centerY - 60, buf, strlen(buf));
        }
        
        // 暂停提示
        if (isPaused) {
            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(255, 255, 255));
            
            int centerX = g_engine->get_screen_width() / 2;
            int centerY = g_engine->get_screen_height() / 2;
            
            TextOutA(hdc, centerX - 30, centerY - 10, "PAUSED", 6);
            TextOutA(hdc, centerX - 55, centerY + 20, "PRESS P TO RESUME", 17);
        }
    }
    
private:
    // 绘制网格中的单个格子
    void draw_grid_cell(HDC hdc, int x, int y, const color& c) {
        // 背景（深色）
        RECT r = {x + 1, y + 1, x + CELL_SIZE - 1, y + CELL_SIZE - 1};
        HBRUSH brush = CreateSolidBrush(c.to_rgb());
        FillRect(hdc, &r, brush);
        DeleteObject(brush);
        
        // 计算高光颜色
        int lr = clamp_max(c.r + 60, 255);
        int lg = clamp_max(c.g + 60, 255);
        int lb = clamp_max(c.b + 60, 255);
        
        // 顶部和左边高光
        HPEN lightPen = CreatePen(PS_SOLID, 1, RGB(lr, lg, lb));
        HPEN oldPen = (HPEN)SelectObject(hdc, lightPen);
        
        MoveToEx(hdc, x + 1, y + CELL_SIZE - 2, NULL);
        LineTo(hdc, x + 1, y + 1);
        LineTo(hdc, x + CELL_SIZE - 2, y + 1);
        
        // 计算阴影颜色
        int dr = clamp_min(c.r - 60, 0);
        int dg = clamp_min(c.g - 60, 0);
        int db = clamp_min(c.b - 60, 0);
        
        // 底部和右边阴影
        HPEN darkPen = CreatePen(PS_SOLID, 1, RGB(dr, dg, db));
        SelectObject(hdc, darkPen);
        
        MoveToEx(hdc, x + CELL_SIZE - 2, y + 1, NULL);
        LineTo(hdc, x + CELL_SIZE - 2, y + CELL_SIZE - 2);
        LineTo(hdc, x + 1, y + CELL_SIZE - 2);
        
        SelectObject(hdc, oldPen);
        DeleteObject(lightPen);
        DeleteObject(darkPen);
    }
};

// ==================== 主游戏类 ====================
class TetrisGame : public engine {
public:
    void on_start() override {
        srand(GetTickCount());
        
        // 创建并添加游戏场景
        TetrisScene* scene = new TetrisScene();
        add_scene(scene);
        switch_scene("TetrisScene");
    }
};

// ==================== 程序入口 ====================
int WINAPI WinMain(HINSTANCE, HINSTANCE, LPSTR, int) {
    // 初始化 GDI+
    gdiplus_init gdiplus;
    
    // 创建游戏实例
    TetrisGame game;
    
    // 启动游戏：窗口大小 800x700
    if (game.start(800, 700, "Tetris - Creatworld Engine")) {
        game.run();
        game.shutdown();
    }
    
    return 0;
}
