#include "../include/Game.h"
#include "../include/maps.h"
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#include <ctime>
#include <algorithm>
#include <random>
const wchar_t* bgmList[4] =
{
    L"assets/audio/bgm1.mp3",
    L"assets/audio/bgm2.mp3",
    L"assets/audio/bgm3.mp3",
    L"assets/audio/bgm4.mp3"
};
// ================= 构造函数 =================
Game::Game()
{
    menuBgmChoice = 0;
    challengeBgmChoice = 1;
    currentBgm = L"";
    dialogIndex = 0;
    textIndex = 0;
    lastCharTime = 0;
    autoLineIndex = 0;
    autoCharIndex = 0;
    autoLastCharTime = 0;
    storyStep = 0;
    mainState = MAIN_MENU;
    gameState = HOME;

    curLevel = 1;

    started = false;

    c_mode = 0;
    c_started = false;
    c_gameOver = false;

    c_padW = 120;
    c_padH = 20;

    srand((unsigned)time(NULL));
}

// ================= 工具 =================
bool Game::isKeyDown(int vk)
{
    return (GetAsyncKeyState(vk) & 0x8000);
}

bool Game::checkMouseLaunch()
{
    if (MouseHit())
    {
        MOUSEMSG m = GetMouseMsg();
        return m.uMsg == WM_LBUTTONDOWN;
    }

    return false;
}

void Game::setFont(int size)
{
    settextstyle(size, 0, L"微软雅黑");
}

// ================= 主循环 =================
void Game::run()
{
    loadimage(&storyImg1, L"assets/images/story1.png", 180, 220);
    loadimage(&storyImg2, L"assets/images/story2.png", 180, 220);
    loadimage(&storyImg3, L"assets/images/story3.png", 180, 220);
    initgraph(WIN_W, WIN_H);

    loadimage(&bg, L"assets/images/bj.png", WIN_W, WIN_H);

    BeginBatchDraw();

    while (true)
    {
        cleardevice();

        putimage(0, 0, &bg);

        globalControl();

        update();

        draw();

        FlushBatchDraw();

        if (mainState == MAIN_MENU && isKeyDown(VK_ESCAPE))
            break;

        Sleep(8);
    }

    EndBatchDraw();

    closegraph();
}

// ================= 主更新 =================
void Game::update()
{
    if (mainState == SPECIAL_QUEST)
        updateSpecial();

    else if (mainState == CHALLENGE_MODE)
        updateChallenge();
}

// ================= 主绘制 =================
void Game::draw()
{
    if (mainState == MAIN_MENU)
    {
        drawMenu();
        return;
    }

    if (mainState == MUSIC_SETTING)
    {
        drawMusicSetting();
        return;
    }

    if (mainState == SPECIAL_QUEST)
    {
        drawSpecial();
        return;
    }

    if (mainState == CHALLENGE_MODE)
    {
        drawChallenge();
        return;
    }
}

// ================= 全局控制 =================
void Game::globalControl()
{
    if (mainState == MAIN_MENU)
    {
        if (isKeyDown('M'))
        {
            mainState = MUSIC_SETTING;
            Sleep(200);
            return;
        }
        if (isKeyDown('1'))
        {
            mainState = SPECIAL_QUEST;
            gameState = HOME;
            curLevel = 1;
            storyStep = 0;
            dialogIndex = 0;
            textIndex = 0;
            initSpecialLevel();
            switchBgm(bgmList[0]);
            Sleep(200);
        }

        if (isKeyDown('2'))
        {
            mainState = CHALLENGE_MODE;
            c_mode = 0;
            switchBgm(bgmList[challengeBgmChoice]);
            Sleep(200);
        }
    }
    if (mainState == MUSIC_SETTING)
    {
        int mx, my;

        if (getMouseClick(mx, my))
        {
            
            for (int i = 0; i < 4; i++)
            {
                int x1 = 120 + i * 150;
                int y1 = 210;
                int x2 = x1 + 120;
                int y2 = y1 + 55;

                if (isInRect(mx, my, x1, y1, x2, y2))
                {
                    menuBgmChoice = i;
                    switchBgm(bgmList[menuBgmChoice]);
                    Sleep(200);
                    return;
                }
            }

            
            for (int i = 0; i < 4; i++)
            {
                int x1 = 120 + i * 150;
                int y1 = 370;
                int x2 = x1 + 120;
                int y2 = y1 + 55;

                if (isInRect(mx, my, x1, y1, x2, y2))
                {
                    challengeBgmChoice = i;
                    switchBgm(bgmList[challengeBgmChoice]);
                    Sleep(200);
                    return;
                }
            }
        }

        if (isKeyDown(VK_ESCAPE))
        {
            mainState = MAIN_MENU;
            switchBgm(bgmList[menuBgmChoice]);
            Sleep(200);
            return;
        }
    }
    else
    {
        if (isKeyDown(VK_ESCAPE))
        {
            mainState = MAIN_MENU;
            Sleep(200);
        }
    }

    // 特殊模式
    if (mainState == SPECIAL_QUEST)
    {
        if (gameState == HOME && checkMouseLaunch())
        {
           
            // 第一关结束剧情
            if (storyStep == 11)
            {
                dialogIndex++;
                textIndex = 0;

                const int lineCount = 7;

                if (dialogIndex >= lineCount)
                {
                    dialogIndex = 0;
                    textIndex = 0;

                    curLevel = 2;
                    initSpecialLevel();
                    switchBgm(bgmList[1]);
                    gameState = PLAYING;
                }

                Sleep(200);
                return;
            }

            // 第二关结束剧情
            if (storyStep == 21)
            {
                dialogIndex++;
                textIndex = 0;

                const int lineCount = 5;

                if (dialogIndex >= lineCount)
                {
                    dialogIndex = 0;
                    textIndex = 0;

                    curLevel = 3;
                    initSpecialLevel();
                    gameState = PLAYING;
                }

                Sleep(200);
                return;
            }

            // 最终结局剧情
            if (storyStep == 31)
            {
                dialogIndex++;
                textIndex = 0;
                if(dialogIndex == 10)
                {
                    playThunder();
                }
                const int lineCount = 15;
                

                if (dialogIndex >= lineCount)
                {
                    dialogIndex = 0;
                    textIndex = 0;
                    stopThunder();
                    storyStep = 32;
                    gameState = HOME;
                }

                Sleep(200);
                return;
            } 
            if (storyStep == 32)
            {
                // 点击后直接进入彩蛋
                storyStep = 40;

                autoLineIndex = 0;
                autoCharIndex = 0;
                autoLastCharTime = GetTickCount();

                dialogIndex = 0;
                textIndex = 0;

                gameState = HOME;

                Sleep(200);
                return;
            }        
            storyStep++;
            dialogIndex = 0;
            textIndex = 0;
            if (storyStep == 1){playThunder();}

            // 开场剧情结束，进入第一关
            if (storyStep >= 4 && storyStep < 10)
            {
                stopThunder();
                gameState = PLAYING;
            }

            Sleep(200);
            return;
        }

        // 失败重开
        if (gameState == FAILED && isKeyDown('R'))
        {
            initSpecialLevel();
            gameState = PLAYING;
            Sleep(200);
            return;
        }

        // 通关返回
        if (gameState == PASSED && isKeyDown(VK_SPACE))
        {
            curLevel = 1;
            storyStep = 0;
            dialogIndex = 0;
            textIndex = 0;
            initSpecialLevel();
            gameState = HOME;
            Sleep(200);
            return;
        }
    }

    // 挑战模式难度
    if (mainState == CHALLENGE_MODE && c_mode == 0)
    {
        if (isKeyDown('1'))
        {
            c_mode = 1;
            initChallengeMode(1);
            Sleep(200);
        }

        if (isKeyDown('2'))
        {
            c_mode = 2;
            initChallengeMode(2);
            Sleep(200);
        }

        if (isKeyDown('3'))
        {
            c_mode = 3;
            initChallengeMode(3);
            Sleep(200);
        }
    }
}

// ================= 主菜单 =================
void Game::drawMenu()
{
    setbkmode(TRANSPARENT);
    settextcolor(YELLOW);
    setFont(60);
    outtextxy(180, 150, L"打砖块秘境");
    setFont(35);
    outtextxy(250, 300, L"1  Special Quest");
    outtextxy(250, 370, L"2  Challenge Mode");
    setFont(24);
    outtextxy(200, 470, L"按数字键选择模式");
    outtextxy(250, 430, L"M  音乐设置");
}

// ================= 特殊模式颜色 =================
COLORREF Game::getBlockColor(int type)
{
    if (type == 1)
    {
        if (curLevel == 1)
            return RGB(150, 100, 220);

        return RGB(255, 80, 80);
    }

    if (type == 2)
        return RGB(200, 200, 200);

    if (type == 3)
        return RGB(80, 150, 255);

    return RGB(150, 150, 150);
}
// ================= 生成砖块 =================
void Game::buildBlocks(int map[][31], int rows)
{
    blocks.clear();

    for (int r = 0; r < rows; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            int t = map[r][c];

            if (!t) continue;

            blocks.emplace_back(
                c * (B_W + GAP),
                r * (B_H + GAP),
                B_W,
                B_H,
                t
            );
        }
    }

    vector<int> ids;

    for (int i = 0; i < blocks.size(); i++)
    {
        ids.push_back(i);
    }

    shuffle(
        ids.begin(),
        ids.end(),
        default_random_engine((unsigned)time(NULL))
    );

    int starTotal = min(TOTAL_STAR, (int)blocks.size());
    for (int i = 0; i < starTotal; i++)
    {
        blocks[ids[i]].isStar = true;
    }
}

// ================= 初始化特殊模式 =================
void Game::initSpecialLevel()
{
    started = false;
    starCount = 0;
    speedMul = 1.2f;

    // 新顺序：
    // 第1关：原第2关 nkuMap
    // 第2关：原第3关 libMap
    // 第3关：原第1关 heartMap
    if (curLevel == 1)
    {
        buildBlocks(nkuMap, nkuRows);
    }
    else if (curLevel == 2)
    {
        buildBlocks(libMap, libRows);
    }
    else
    {
        buildBlocks(heartMap, heartRows);
    }

    padX = WIN_W / 2 - PAD_W / 2;
    padY = WIN_H - 60;

    ballX = WIN_W / 2;
    ballY = padY - BALL_R - 2;

    dx = (rand() % 3 + 2) * (rand() % 2 ? 1 : -1);
    dy = -3;
}
// ================= 更新特殊模式 =================
void Game::updateSpecial()
{
    if (gameState != PLAYING)
        return;

    // 挡板控制
    if (isKeyDown('A'))
        padX -= 8;

    if (isKeyDown('D'))
        padX += 8;

    if (isKeyDown('W'))
        padY -= 6;

    if (isKeyDown('S'))
        padY += 6;

    clamp(padX, 0, WIN_W - PAD_W);

    clamp(padY, WIN_H / 2, WIN_H - PAD_H);

    // 鼠标发球
    if (!started && checkMouseLaunch())
    {
        started = true;
    }

    if (!started)
        return;

    // 小球移动
    ballX += dx * speedMul;

    ballY += dy * speedMul;

    // 左右边界
    if (ballX - BALL_R <= 0)
    {
        ballX = BALL_R;

        dx = -dx;
    }

    if (ballX + BALL_R >= WIN_W)
    {
        ballX = WIN_W - BALL_R;

        dx = -dx;
    }

    // 上边界
    if (ballY - BALL_R <= 0)
    {
        ballY = BALL_R;

        dy = -dy;
    }

    // 下边界
    if (ballY + BALL_R >= WIN_H)
    {
        gameState = FAILED;

        return;
    }

    // 挡板碰撞
    if (ballY + BALL_R >= padY &&
        ballY <= padY + PAD_H &&
        ballX >= padX &&
        ballX <= padX + PAD_W &&
        dy > 0)
    {
        dy = -abs(dy);

        double hit =
            (ballX - (padX + PAD_W / 2.0))
            / (PAD_W / 2.0);

        dx = (float)(hit * 4);
    }

    // 砖块碰撞
    for (auto& b : blocks)
    {
        if (!b.exist)
            continue;

        if (ballX + BALL_R > b.x &&
            ballX - BALL_R < b.x + b.w &&
            ballY + BALL_R > b.y &&
            ballY - BALL_R < b.y + b.h)
        {
            b.exist = false;

            dy = -dy;

            if (b.isStar)
            {
                starCount++;
            }

            break;
        }
    }

    // 通关

    if (starCount >= TOTAL_STAR)
    {
        if (curLevel == 1)
        {
            storyStep = 10;

            gameState = HOME;

            return;
        }
        else if (curLevel == 2)
        {
            storyStep = 20;

            gameState = HOME;

            return;
        }
        else
        {
            storyStep = 31;

            dialogIndex = 0;

            textIndex = 0;
            switchBgm(bgmList[2]);
            gameState = HOME;

            return;
        }
    }
}
   
// ================= 绘制特殊模式 =================
void Game::drawSpecial()
{
    // 首页
    if (gameState == HOME)
    {
        setbkmode(TRANSPARENT);

        if (storyStep == 0)
        {
            putimage(20, 340, &storyImg1);
        }
        else if (storyStep == 1)
        {
            putimage(20, 340, &storyImg1);          
            drawAlphaRect(0, 0, WIN_W, WIN_H, RGB(0, 0, 0), 90);

            setbkmode(TRANSPARENT);
            settextcolor(RGB(210, 220, 255));
            setFont(24);
            outtextxy(210, 120, L"深蓝色的月光洒满海边的沙地。");
            outtextxy(210, 155, L"少年闰土手握钢叉，守候着那只偷瓜的猹");
            outtextxy(210, 190, L"忽然间，他在瓜田旁发现了一个泛着幽蓝光芒的古老木盒。");
            outtextxy(210, 240, L"“这是啥稀奇东西……”");
            outtextxy(210, 290, L"好奇心驱使下，闰土缓缓打开了木盒。");
            outtextxy(210, 325, L"刹那之间，一道刺眼白光冲天而起。");
            outtextxy(210, 360, L"狂风呼啸，天地翻转。");
            outtextxy(210, 410, L"当闰土再次睁开双眼时——");
            outtextxy(210, 445, L" 他已经来到了一片从未见过的神秘之境……");
            settextcolor(YELLOW);

            setFont(22);
        }

        else if (storyStep == 2)
        {
            putimage(20, 340, &storyImg2);
        }
        else if (storyStep == 3)
        {
            putimage(20, 340, &storyImg2);

            drawAlphaRect(230, 380, 760, 540, RGB(20, 20, 40), 170);

            setlinecolor(WHITE);
            roundrect(230, 380, 760, 540, 20, 20);

            settextcolor(WHITE);
            setFont(24);
            drawTypingText(255, 415, L"神秘声音：想知道你在哪儿吗？");
            drawTypingText(255, 455, L"收集三颗星星，获得线索！");
        }
        else if (storyStep == 10)
        {
            putimage(20, 340, &storyImg1);
        }
        else if (storyStep == 11)
        {
            putimage(20, 340, &storyImg1);
            setbkmode(TRANSPARENT);
            settextcolor(WHITE);
            setFont(24);
            drawAlphaRect(230, 420, 760, 520, RGB(20, 20, 40), 170);
            setlinecolor(WHITE);
            roundrect(230, 420, 760, 520, 20, 20);
            wstring lines[] =
            {
                L"闰土缓缓站起身，望向远处陌生而璀璨的夜空。",
                L"“这里……莫非便是南开？”",
                L"低沉而空灵的声音，在黑暗中缓缓回荡。",
                L"“不错。这里，是2026年的南开。”",
                L"闰土微微一怔，握紧了手中的钢叉。",
                L"“南开的标志之地……究竟在何处？”",
                L"“完成接下来的挑战，你将获得前往下一片区域的线索。”",
            };
            int lineCount = sizeof(lines) / sizeof(lines[0]);

            if (dialogIndex >= lineCount)
                dialogIndex = lineCount - 1;

            drawTypingText(255, 460, lines[dialogIndex].c_str());


            return;
        }
        else if (storyStep == 20)
        {
            putimage(20, 340, &storyImg2);
        }
        else if (storyStep == 21)
        {
            putimage(20, 340, &storyImg2);
            setbkmode(TRANSPARENT);
            settextcolor(WHITE);
            setFont(24);
            drawAlphaRect(230, 420, 760, 520, RGB(20, 20, 40), 170);
            setlinecolor(WHITE);
            roundrect(230, 420, 760, 520, 20, 20);
            wstring lines[] =
            {
                L"闰土望向灯火通明的楼宇，神情愈发疑惑",
                L"“这里的人……为何总聚在书阁之中？”",
                L"“南开之人，究竟最看重怎样的品德？”",
                L"黑暗中的声音再次缓缓响起",
                L"“完成接下来的挑战，你自然会得到答案。”",


            };
            int lineCount = sizeof(lines) / sizeof(lines[0]);

            if (dialogIndex >= lineCount)
                dialogIndex = lineCount - 1;

            drawTypingText(255, 460, lines[dialogIndex].c_str());
            return;
        }
        else if (storyStep == 30)
        {
            putimage(20, 340, &storyImg3);
        }

        else if (storyStep == 31)
        {
            putimage(20, 340, &storyImg3);

            setbkmode(TRANSPARENT);

            settextcolor(WHITE);

            setFont(24);

            drawAlphaRect(230, 420, 760, 520, RGB(20, 20, 40), 170);

            setlinecolor(WHITE);

            roundrect(230, 420, 760, 520, 20, 20);

            wstring lines[] =
            {
                L"闰土缓缓抬起头，望向远处仍旧灯火通明的校园。",
                L"“原来……”",
                L"“这里的人，即便深夜仍伏案求学。”",
                L"“是为了让国家变得更好。”",
                L"黑暗中的声音终于再次响起。",
                L"“不错。”",
                L"“爱国、公能，正是南开百年来始终不变的精神。”",
                L"闰土低头望着手中的钢叉，若有所思。",
                L"“原来百年之后……”",
                L"“仍有人愿为家国而读书。”",
                L"忽然之间，那只沉寂许久的月光宝盒，再次泛起耀眼蓝光。",
                L"狂风再度席卷而来，星空扭曲，天地翻转。",
                L"当闰土再次睁开双眼时，海风依旧，月色如初。",
                L"仿佛刚才的一切，都只是一场遥远而真实的梦。",
                L"而那片名为南开的星光，仍在另一个时代，静静闪耀。",
            };
            int lineCount = sizeof(lines) / sizeof(lines[0]);
            if (dialogIndex >= lineCount)
                dialogIndex = lineCount - 1;
            drawTypingText(255, 460, lines[dialogIndex].c_str());
            return;
        }
        else if (storyStep == 32)
        {
            drawAlphaRect(0, 0, WIN_W, WIN_H, RGB(0, 0, 0), 150);
            setbkmode(TRANSPARENT);
            settextcolor(RGB(210, 220, 255));
            setFont(36);
            outtextxy(250, 180, L"允公允能，日新月异");
            settextcolor(RGB(255, 230, 120));
            setFont(42);
            outtextxy(240, 260, L"始于1919，奔赴2026");
            settextcolor(WHITE);
            setFont(42);
            outtextxy(250, 350, L"欢迎报考南开大学");
            settextcolor(RGB(180, 200, 255));
            setFont(26);
            outtextxy(350, 450, L"星光仍将延续，故事由你开启。");
            return;
        }

        else if (storyStep == 40)
        {
            drawAlphaRect(0, 0, WIN_W, WIN_H, RGB(0, 0, 0), 170);
            setbkmode(TRANSPARENT);
            settextcolor(RGB(220, 225, 255));
            setFont(24);
            wstring lines[] =
            {
                L"如果世上真有月光宝盒，",
                L"也许很多故事，都能重新来过。",
                L"也许错过的人，还能再见一面。",
                L"也许没说出口的话，终于能被听见。",
                L"可月光能照亮来路，",
                L"却不能替人走完前方。",
                L"人终究不能一直回头。",
                L"那些遗憾，并不是生命的败笔。",
                L"它们只是提醒我们，",
                L"曾经认真地爱过、盼过、奔跑过。",
                L"所以啊，",
                L"若再遇见想守护的东西，",
                L"就别等到失去以后，",
                L"才想起要握紧。"
            };
            int lineCount = sizeof(lines) / sizeof(lines[0]);
            drawAutoTypingLines(120, 70, lines, lineCount, 35);
            if (!playedWelcomeSfx)
            {
                playSfx(L"assets/audio/moon.wav"); 
                playedWelcomeSfx = true;
            }
            if (autoLineIndex >= lineCount)
            {
                settextcolor(YELLOW);
                setFont(20);
                outtextxy(560, 540, L"完结");
            }             
            return;
        }
        return;
    } 
    for (auto& b : blocks)
    {
        if (!b.exist)
            continue;

        setfillcolor(getBlockColor(b.type));

        solidrectangle(
            b.x,
            b.y,
            b.x + b.w,
            b.y + b.h
        );       
        if (b.isStar)
        {
            setfillcolor(YELLOW);

            solidcircle(
                b.x + b.w / 2,
                b.y + b.h / 2,
                6
            );
        }
    }    
    setfillcolor(RGB(100, 255, 200));

    solidrectangle(
        padX,
        padY,
        padX + PAD_W,
        padY + PAD_H
    );   
    setfillcolor(WHITE);

    solidcircle(
        (int)ballX,
        (int)ballY,
        BALL_R
    );   
    settextcolor(YELLOW);
    setFont(24);
    wchar_t buf[64];
    swprintf_s(
        buf,
        L"关卡：%d  星星：%d/%d",
        curLevel,
        starCount,
        TOTAL_STAR
    );
    outtextxy(240, 530, buf);
    if (!started)
    {   settextcolor(RED);
        setFont(36);
        outtextxy(
            230,
            260,
            L"点击鼠标左键开始"
        );
    }
    if (gameState == FAILED)
    {
        settextcolor(RED);
        setFont(50);
        outtextxy(280, 220, L"游戏失败");
        setFont(28);
        outtextxy(
            210,
            320,
            L"按 R 重新挑战"
        );
    }   
    if (gameState == PASSED)
    {
        settextcolor(GREEN);
        setFont(50);
        outtextxy(220, 220, L"完美通关！");
        setFont(28);
        outtextxy(
            180,
            320,
            L"按 空格 返回主页"
        );
    }
}
void Game::drawMusicSetting()
{
    setbkmode(TRANSPARENT);

    settextcolor(RGB(210, 220, 255));
    setFont(42);
    outtextxy(260, 70, L"音乐设置");

    settextcolor(WHITE);
    setFont(26);
    outtextxy(120, 160, L"主页音乐");

    for (int i = 0; i < 4; i++)
    {
        int x1 = 120 + i * 150;
        int y1 = 210;
        int x2 = x1 + 120;
        int y2 = y1 + 55;

        if (menuBgmChoice == i)
            setfillcolor(RGB(80, 100, 180));
        else
            setfillcolor(RGB(30, 30, 60));

        solidroundrect(x1, y1, x2, y2, 15, 15);

        setlinecolor(WHITE);
        roundrect(x1, y1, x2, y2, 15, 15);

        settextcolor(WHITE);
        setFont(22);

        wchar_t buf[32];
        swprintf_s(buf, L"BGM %d", i + 1);
        outtextxy(x1 + 25, y1 + 15, buf);
    }

    settextcolor(WHITE);
    setFont(26);
    outtextxy(120, 320, L"挑战模式音乐");

    for (int i = 0; i < 4; i++)
    {
        int x1 = 120 + i * 150;
        int y1 = 370;
        int x2 = x1 + 120;
        int y2 = y1 + 55;

        if (challengeBgmChoice == i)
            setfillcolor(RGB(80, 100, 180));
        else
            setfillcolor(RGB(30, 30, 60));

        solidroundrect(x1, y1, x2, y2, 15, 15);

        setlinecolor(WHITE);
        roundrect(x1, y1, x2, y2, 15, 15);

        settextcolor(WHITE);
        setFont(22);

        wchar_t buf[32];
        swprintf_s(buf, L"BGM %d", i + 1);
        outtextxy(x1 + 25, y1 + 15, buf);
    }

    settextcolor(YELLOW);
    setFont(20);
    outtextxy(230, 520, L"点击 BGM 按钮选择，按 ESC 返回主页");
}
// ================= 剩余砖块 =================
int Game::getRemainBlocks()
{
    int cnt = 0;

    for (auto& b : c_blocks)
    {
        if (b.exist)
            cnt++;
    }

    return cnt;
}

// ================= 初始化挑战模式 =================
void Game::initChallengeMode(int mode)
{
    c_blocks.clear();

    c_started = false;

    c_gameOver = false;

    c_score = 0;

    c_padX = 350;

    c_padY = 500;

    c_ballX = 400;

    c_ballY = 450;

    c_dx = 0;

    c_dy = 0;

    int cols;

    if (mode == 1)
    {
        c_speedMul = 1.3f;

        c_blockW = 76;

        c_blockH = 30;

        scorePer = 10;

        cols = 10;
    }
    else if (mode == 2)
    {
        c_speedMul = 1.6f;

        c_blockW = 76;

        c_blockH = 30;

        scorePer = 10;

        cols = 10;
    }
    else
    {
        c_speedMul = 2.0f;

        c_blockW = 36;

        c_blockH = 30;

        scorePer = 5;

        cols = 20;
    }

    for (int r = 0; r < C_ROWS; r++)
    {
        for (int c = 0; c < cols; c++)
        {
            c_blocks.emplace_back(
                c * (c_blockW + 4),
                r * (c_blockH + 4),
                c_blockW,
                c_blockH
            );
        }
    }

    totalScore =
        cols * C_ROWS * scorePer;
}

// ================= 更新挑战模式 =================
void Game::updateChallenge()
{
    if (c_gameOver)
        return;

    // 还没选难度
    if (c_mode == 0)
        return;

    // WASD移动
    if (isKeyDown('W'))
        c_padY -= 5;

    if (isKeyDown('S'))
        c_padY += 5;

    if (isKeyDown('A'))
        c_padX -= 8;

    if (isKeyDown('D'))
        c_padX += 8;

    clamp(c_padX, 0, WIN_W - c_padW);

    clamp(c_padY, 300, 580 - c_padH);

    // 鼠标发球
    if (!c_started && checkMouseLaunch())
    {
        c_started = true;

        c_dx = (rand() % 7) - 3;

        if (c_dx == 0)
            c_dx = 2;

        c_dy = -5;
    }

    // 未开始
    if (!c_started)
    {
        c_ballX = c_padX + c_padW / 2.0f;

        c_ballY = c_padY - BALL_R - 2;

        return;
    }

    // 小球移动
    c_ballX += c_dx * c_speedMul;

    c_ballY += c_dy * c_speedMul;

    // 左右
    if (c_ballX - BALL_R <= 0)
    {
        c_ballX = BALL_R;

        c_dx = -c_dx;
    }

    if (c_ballX + BALL_R >= WIN_W)
    {
        c_ballX = WIN_W - BALL_R;

        c_dx = -c_dx;
    }

    // 上边界
    if (c_ballY - BALL_R <= 0)
    {
        c_ballY = BALL_R;

        c_dy = -c_dy;
    }

    // 下边界
    if (c_ballY + BALL_R >= WIN_H)
    {
        c_gameOver = true;
    }

    // 挡板碰撞
    if (c_ballY + BALL_R >= c_padY &&
        c_ballY <= c_padY + c_padH &&
        c_ballX >= c_padX &&
        c_ballX <= c_padX + c_padW &&
        c_dy > 0)
    {
        double hit =
            (c_ballX - (c_padX + c_padW / 2.0))
            / (c_padW / 2.0);

        c_dx = (float)(hit * 4);

        c_dy = -abs(c_dy);
    }

    // 砖块碰撞
    for (auto& b : c_blocks)
    {
        if (!b.exist)
            continue;

        if (c_ballX > b.x &&
            c_ballX < b.x + b.w &&
            c_ballY > b.y &&
            c_ballY < b.y + b.h)
        {
            b.exist = false;

            c_dy = -c_dy;

            c_score += scorePer;

            break;
        }
    }

    // 通关
    if (getRemainBlocks() == 0)
    {
        c_gameOver = true;
    }
}

// ================= 绘制挑战模式 =================
void Game::drawChallenge()
{
    // 选择难度
    if (c_mode == 0)
    {
        settextcolor(WHITE);

        setFont(50);

        outtextxy(220, 120, L"请选择难度");

        setFont(35);

        outtextxy(300, 240, L"1 简单模式");

        outtextxy(300, 320, L"2 中等模式");

        outtextxy(300, 400, L"3 困难模式");

        return;
    }

    // 绘制砖块
    for (auto& b : c_blocks)
    {
        if (!b.exist)
            continue;

        setfillcolor(
            RGB(160, 210, 255)
        );

        solidrectangle(
            b.x,
            b.y,
            b.x + b.w,
            b.y + b.h
        );
    }

    // 挡板
    setfillcolor(RGB(100, 255, 200));

    solidrectangle(
        c_padX,
        c_padY,
        c_padX + c_padW,
        c_padY + c_padH
    );

    // 小球
    setfillcolor(WHITE);

    solidcircle(
        (int)c_ballX,
        (int)c_ballY,
        BALL_R
    );

    // 分数
    settextcolor(YELLOW);

    setFont(24);

    wchar_t buf[64];

    swprintf_s(
        buf,
        L"分数：%d / %d",
        c_score,
        totalScore
    );

    outtextxy(30, 20, buf);

    // 未开始
    if (!c_started)
    {
        settextcolor(RED);

        setFont(40);

        outtextxy(
            240,
            260,
            L"点击鼠标左键开始"
        );
    }

    // 游戏结束
    if (c_gameOver)
    {
        settextcolor(WHITE);

        setFont(50);

        outtextxy(
            260,
            220,
            L"游戏结束"
        );

        setFont(30);

        wchar_t scoreBuf[64];

        swprintf_s(
            scoreBuf,
            L"最终得分：%d",
            c_score
        );

        outtextxy(
            280,
            320,
            scoreBuf
        );
    }
}
void Game::drawAlphaRect(int x1, int y1, int x2, int y2, COLORREF color, int alpha)
{
    DWORD* buffer = GetImageBuffer();

    int r = GetRValue(color);
    int g = GetGValue(color);
    int b = GetBValue(color);

    for (int y = y1; y <= y2; y++)
    {
        if (y < 0 || y >= WIN_H) continue;

        for (int x = x1; x <= x2; x++)
        {
            if (x < 0 || x >= WIN_W) continue;

            DWORD& pixel = buffer[y * WIN_W + x];

            int oldR = GetRValue(pixel);
            int oldG = GetGValue(pixel);
            int oldB = GetBValue(pixel);

            int newR = (r * alpha + oldR * (255 - alpha)) / 255;
            int newG = (g * alpha + oldG * (255 - alpha)) / 255;
            int newB = (b * alpha + oldB * (255 - alpha)) / 255;

            pixel = RGB(newR, newG, newB);
        }
    }
}
void Game::drawTypingText(int x, int y, const wstring& fullText)
{
    DWORD now = GetTickCount();

    // 每30毫秒显示一个字
    if (now - lastCharTime > 30)
    {
        if (textIndex < fullText.size())
        {
            textIndex++;

            lastCharTime = now;
        }
    }

    wstring showText =
        fullText.substr(0, textIndex);

    outtextxy(x, y, showText.c_str());
}
void Game::stopBgm()
{
    mciSendString(L"stop bgm", NULL, 0, NULL);
    mciSendString(L"close bgm", NULL, 0, NULL);
    currentBgm = L"";
}

void Game::playBgm(const wchar_t* filename)
{
    wchar_t cmd[256];

    swprintf_s(cmd, L"open \"%s\" alias bgm", filename);
    mciSendString(cmd, NULL, 0, NULL);

    mciSendString(L"play bgm repeat", NULL, 0, NULL);

    currentBgm = filename;
}

void Game::switchBgm(const wchar_t* filename)
{
    if (currentBgm == filename)
        return;

    stopBgm();
    playBgm(filename);
}

void Game::playSfx(const wchar_t* filename)
{
    PlaySound(filename, NULL, SND_FILENAME | SND_ASYNC);
}
bool Game::isInRect(int x, int y, int left, int top, int right, int bottom)
{
    return x >= left && x <= right && y >= top && y <= bottom;
}

bool Game::getMouseClick(int& mx, int& my)
{
    if (MouseHit())
    {
        MOUSEMSG msg = GetMouseMsg();

        if (msg.uMsg == WM_LBUTTONDOWN)
        {
            mx = msg.x;
            my = msg.y;
            return true;
        }
    }

    return false;
}
void Game::playThunder()
{
    mciSendString(L"close thunder", NULL, 0, NULL);
    mciSendString(L"open \"assets/audio/thunder.mp3\" alias thunder", NULL, 0, NULL);
    mciSendString(L"setaudio thunder volume to 500", NULL, 0, NULL);
    mciSendString(L"play thunder", NULL, 0, NULL);
}

void Game::stopThunder()
{
    mciSendString(L"stop thunder", NULL, 0, NULL);
    mciSendString(L"close thunder", NULL, 0, NULL);
}
void Game::drawAutoTypingLines(int x, int y, const wstring lines[], int lineCount, int lineSpacing)
{
    DWORD now = GetTickCount();

    if (autoLineIndex < lineCount && now - autoLastCharTime > 45)
    {
        autoCharIndex++;
        autoLastCharTime = now;

        if (autoCharIndex > lines[autoLineIndex].size())
        {
            autoCharIndex = 0;
            autoLineIndex++;
        }
    }

    for (int i = 0; i < lineCount; i++)
    {
        if (i < autoLineIndex)
        {
            outtextxy(x, y + i * lineSpacing, lines[i].c_str());
        }
        else if (i == autoLineIndex && autoLineIndex < lineCount)
        {
            wstring showText = lines[i].substr(0, autoCharIndex);
            outtextxy(x, y + i * lineSpacing, showText.c_str());
        }
    }
}