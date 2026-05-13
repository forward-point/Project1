#pragma once

#include <graphics.h>
#include <windows.h>
#include <vector>
#include <string>

using namespace std;

// ================= 常量 =================
const int WIN_W = 800;
const int WIN_H = 600;

const int B_W = 24;
const int B_H = 18;
const int GAP = 2;
const int COLS = 31;

const int BALL_R = 10;

const int PAD_W = 120;
const int PAD_H = 20;

const int TOTAL_STAR = 3;
const int C_ROWS = 5;

// ================= 状态 =================
enum MainState
{   
    MAIN_MENU,
    SPECIAL_QUEST,
    CHALLENGE_MODE,
    MUSIC_SETTING
};

enum GameState
{
    HOME,
    PLAYING,
    FAILED,
    PASSED
};

// ================= 特殊模式砖块 =================
struct Block
{
    int x, y, w, h, type;
    bool exist;
    bool isStar;

    Block(int x_, int y_, int w_, int h_, int t_)
        : x(x_),
        y(y_),
        w(w_),
        h(h_),
        type(t_),
        exist(true),
        isStar(false)
    {
    }
};

// ================= 挑战模式砖块 =================
struct CBlock
{
    int x, y, w, h;
    bool exist;

    CBlock(int x_, int y_, int w_, int h_)
        : x(x_),
        y(y_),
        w(w_),
        h(h_),
        exist(true)
    {
    }
};

// ================= 游戏类 =================
class Game
{
public:

    Game();

    void run();

private:

    // ================= 基础 =================
    IMAGE bg;
    IMAGE storyImg1;
    IMAGE storyImg2;
    IMAGE storyImg3;
    int storyStep;
    int dialogIndex;
    wstring currentText;
    int textIndex;
    DWORD lastCharTime;
    int autoLineIndex;
    int autoCharIndex;
    DWORD autoLastCharTime;
    MainState mainState;
    GameState gameState;
    
    

    int menuBgmChoice;
    int challengeBgmChoice;
    wstring currentBgm;

    void playBgm(const wchar_t* filename);
    void stopBgm();
    void switchBgm(const wchar_t* filename);
    void playSfx(const wchar_t* filename);
    void playThunder();
    void stopThunder();
    
    
    void drawMusicSetting();

    // ================= 特殊模式 =================
    vector<Block> blocks;

    float ballX;
    float ballY;

    float dx;
    float dy;

    float speedMul;

    int padX;
    int padY;

    int curLevel;

    int starCount;

    bool started;

    // ================= 挑战模式 =================
    vector<CBlock> c_blocks;

    float c_ballX;
    float c_ballY;

    float c_dx;
    float c_dy;

    float c_speedMul;

    int c_padX;
    int c_padY;

    int c_padW;
    int c_padH;

    int c_mode;

    int c_blockW;
    int c_blockH;

    int c_score;
    int totalScore;
    int scorePer;

    bool c_started;
    bool c_gameOver;

    // ================= 主流程 =================
    void update();
    void draw();

    // ================= 输入 =================
    void globalControl();

    // ================= 主菜单 =================
    void drawMenu();

    // ================= 特殊模式 =================
    void initSpecialLevel();
    void drawTypingText(int x, int y, const wstring& fullText);
    void drawAutoTypingLines(int x, int y, const wstring lines[], int lineCount, int lineSpacing);
    void buildBlocks(int map[][31], int rows);

    void updateSpecial();

    void drawSpecial();

    COLORREF getBlockColor(int type);

    // ================= 挑战模式 =================
    void initChallengeMode(int mode);
    void drawAlphaRect(int x1, int y1, int x2, int y2, COLORREF color, int alpha);
    void updateChallenge();

    void drawChallenge();

    int getRemainBlocks();

    // ================= 工具 =================
    bool isKeyDown(int vk);
    bool playedWelcomeSfx = false;
    bool checkMouseLaunch();
    bool getMouseClick(int& mx, int& my);
    bool isInRect(int x, int y, int left, int top, int right, int bottom);
    void setFont(int size);

    template<typename T>
    void clamp(T& v, T minv, T maxv)
    {
        if (v < minv) v = minv;
        if (v > maxv) v = maxv;
    }
};
