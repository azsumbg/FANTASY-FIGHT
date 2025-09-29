#include "framework.h"
#include "FANTASY FIGHT.h"
#include <mmsystem.h>
#include <d2d1.h>
#include <dwrite.h>
#include "D2BMPLOADER.h"
#include "FCheck.h"
#include "ErrH.h"
#include "gifresizer.h"
#include "elfshelper.h"
#include <vector>
#include <chrono>

#include <clocale>

#pragma comment(lib, "winmm.lib")
#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "dwrite.lib")
#pragma comment(lib, "d2bmploader.lib")
#pragma comment(lib, "fcheck.lib")
#pragma comment(lib, "errh.lib")
#pragma comment(lib, "gifresizer.lib")
#pragma comment(lib, "elfshelper.lib")

constexpr wchar_t bWinClassName[]{ L"FANTASY_HERO" };
constexpr char tmp_file[]{ ".\\res\\data\\temp.dat" };
constexpr wchar_t Ltmp_file[]{ L".\\res\\data\\temp.dat" };
constexpr wchar_t sound_file[]{ L".\\res\\snd\\main.wav" };
constexpr wchar_t save_file[]{ L".\\res\\data\\save.dat" };
constexpr wchar_t record_file[]{ L".\\res\\data\\record.dat" };
constexpr wchar_t help_file[]{ L".\\res\\data\\help.dat" };

constexpr int mNew{ 1001 };
constexpr int mLvl{ 1002 };
constexpr int mExit{ 1003 };

constexpr int mLoad{ 1004 };
constexpr int mSave{ 1005 };
constexpr int mHoF{ 1006 };

constexpr int no_record{ 2001 };
constexpr int first_record{ 2002 };
constexpr int record{ 2003 };

/////////////////////////////////////////////////////////////////////

WNDCLASS bWinClass{};
HINSTANCE bIns{ nullptr };
HWND bHwnd{ nullptr };
HICON mainIcon{ nullptr };
HCURSOR mainCursor{ nullptr };
HCURSOR outCursor{ nullptr };
HMENU bBar{ nullptr };
HMENU bMain{ nullptr };
HMENU bStore{ nullptr };
HDC PaintDC{ nullptr };
PAINTSTRUCT bPaint{};
MSG bMsg{};
BOOL bRet{ 0 };
POINT cur_pos{};
UINT bTimer{ 0 };

D2D1_RECT_F b1Rect{ 10.0f, 0, scr_width / 3 - 40.0f, 50.0f };
D2D1_RECT_F b2Rect{ scr_width / 3 + 10.0f, 0, scr_width * 2 / 3 - 40.0f, 50.0f };
D2D1_RECT_F b3Rect{ scr_width * 2 / 3 + 10.0f, 0, scr_width - 40.0f, 50.0f };

D2D1_RECT_F b1TxtRect{ 30.0f, 10.0f, scr_width / 3 - 40.0f, 50.0f };
D2D1_RECT_F b2TxtRect{ scr_width / 3 + 30.0f, 10.0f, scr_width * 2 / 3 - 40.0f, 50.0f };
D2D1_RECT_F b3TxtRect{ scr_width * 2 / 3 + 30.0f, 10.0f, scr_width - 40.0f, 50.0f };

wchar_t current_player[16]{ L"ONE HERO" };

bool pause{ false };
bool in_client{ true };
bool sound{ true };
bool show_help{ false };
bool name_set{ false };
bool b1Hglt{ false };
bool b2Hglt{ false };
bool b3Hglt{ false };

bool killed = false;

int level = 1;
int score = 0;
int mins = 0;
int secs = 300;

//////////////////////////////////////////////////////

ID2D1Factory* iFactory{ nullptr };
ID2D1HwndRenderTarget* Draw{ nullptr };

ID2D1RadialGradientBrush* b1BckgBrush{ nullptr };
ID2D1RadialGradientBrush* b2BckgBrush{ nullptr };
ID2D1RadialGradientBrush* b3BckgBrush{ nullptr };

ID2D1SolidColorBrush* statusBckgBrush{ nullptr };

ID2D1SolidColorBrush* txtBrush{ nullptr };
ID2D1SolidColorBrush* hgltBrush{ nullptr };
ID2D1SolidColorBrush* inactBrush{ nullptr };

IDWriteFactory* iWriteFactory{ nullptr };
IDWriteTextFormat* nrmTextFormat{ nullptr };
IDWriteTextFormat* midTextFormat{ nullptr };
IDWriteTextFormat* bigTextFormat{ nullptr };

ID2D1Bitmap* bmpBlueHouse{ nullptr };
ID2D1Bitmap* bmpBrownHouse{ nullptr };
ID2D1Bitmap* bmpGreenHouse{ nullptr };
ID2D1Bitmap* bmpYellowHouse{ nullptr };
ID2D1Bitmap* bmpPurpleHouse{ nullptr };
ID2D1Bitmap* bmpRedHouse{ nullptr };

ID2D1Bitmap* bmpDirt{ nullptr };
ID2D1Bitmap* bmpGrass1{ nullptr };
ID2D1Bitmap* bmpGrass2{ nullptr };
ID2D1Bitmap* bmpPath{ nullptr };
ID2D1Bitmap* bmpRIP{ nullptr };
ID2D1Bitmap* bmpWater{ nullptr };
ID2D1Bitmap* bmpRock1{ nullptr };
ID2D1Bitmap* bmpRock2{ nullptr };
ID2D1Bitmap* bmpTree1{ nullptr };
ID2D1Bitmap* bmpTree2{ nullptr };
ID2D1Bitmap* bmpTree3{ nullptr };

ID2D1Bitmap* bmpLifePotion{ nullptr };
ID2D1Bitmap* bmpManaPotion{ nullptr };

ID2D1Bitmap* bmpEvil1L[60]{ nullptr };
ID2D1Bitmap* bmpEvil1R[60]{ nullptr };

ID2D1Bitmap* bmpEvil2L[4]{ nullptr };
ID2D1Bitmap* bmpEvil2R[4]{ nullptr };

ID2D1Bitmap* bmpEvil3L[16]{ nullptr };
ID2D1Bitmap* bmpEvil3R[16]{ nullptr };

ID2D1Bitmap* bmpEvil4L[23]{ nullptr };
ID2D1Bitmap* bmpEvil4R[23]{ nullptr };

ID2D1Bitmap* bmpHeroAL[25]{ nullptr };
ID2D1Bitmap* bmpHeroAR[25]{ nullptr };

ID2D1Bitmap* bmpHeroIdleL[10]{ nullptr };
ID2D1Bitmap* bmpHeroIdleR[10]{ nullptr };

ID2D1Bitmap* bmpIntro[41]{ nullptr };

////////////////////////////////////////////////////

dll::FIELD Field{};
dll::RANDIT Randerer{};



///////////////////////////////////////////////////
template<typename T> concept HasRelease = requires(T check)
{
    check.Release();
};
template<HasRelease T> bool ClearMem(T** ptr)
{
    if (*ptr)
    {
        (*ptr)->Release();
        (*ptr) = nullptr;
        return true;
    }
    return false;
};
void LogError(LPCWSTR what)
{
    std::wofstream err(L".\\res\\data\\error.log", std::ios::app);
    err << what << L" Time stamp: " << std::chrono::system_clock::now() << std::endl;
    err.close();
}
void ReleaseResources()
{
    if (!ClearMem(&iFactory))LogError(L"Error releasing iFactory !");
    if (!ClearMem(&Draw))LogError(L"Error releasing Draw !");
    if (!ClearMem(&b1BckgBrush))LogError(L"Error releasing b1BckgBrush !");
    if (!ClearMem(&b2BckgBrush))LogError(L"Error releasing b2BckgBrush !");
    if (!ClearMem(&b3BckgBrush))LogError(L"Error releasing b3BckgBrush !");
    if (!ClearMem(&statusBckgBrush))LogError(L"Error releasing statusBckgBrush !");
    if (!ClearMem(&txtBrush))LogError(L"Error releasing txtBrush !");
    if (!ClearMem(&hgltBrush))LogError(L"Error releasing hgltBrush !");
    if (!ClearMem(&inactBrush))LogError(L"Error releasing inactBrush !");

    if (!ClearMem(&iWriteFactory))LogError(L"Error releasing iWriteFactory !");
    if (!ClearMem(&nrmTextFormat))LogError(L"Error releasing nrmTextFormat !");
    if (!ClearMem(&midTextFormat))LogError(L"Error releasing midTextFormat !");
    if (!ClearMem(&bigTextFormat))LogError(L"Error releasing bigTextFormat !");

    if (!ClearMem(&bmpBlueHouse))LogError(L"Error releasing bmpBlueHouse !");
    if (!ClearMem(&bmpBrownHouse))LogError(L"Error releasing bmpBrownHouse !");
    if (!ClearMem(&bmpRedHouse))LogError(L"Error releasing bmpRedHouse !");
    if (!ClearMem(&bmpGreenHouse))LogError(L"Error releasing bmpGreenHouse !");
    if (!ClearMem(&bmpPurpleHouse))LogError(L"Error releasing bmpPurpleHouse !");
    if (!ClearMem(&bmpYellowHouse))LogError(L"Error releasing bmpYellowHouse !");

    if (!ClearMem(&bmpDirt))LogError(L"Error releasing bmpDirt !");
    if (!ClearMem(&bmpGrass1))LogError(L"Error releasing bmpGrass1 !");
    if (!ClearMem(&bmpGrass2))LogError(L"Error releasing bmpGrass2 !");
    if (!ClearMem(&bmpPath))LogError(L"Error releasing bmpPath !");
    if (!ClearMem(&bmpRIP))LogError(L"Error releasing bmpRIP !");
    if (!ClearMem(&bmpWater))LogError(L"Error releasing bmpWater !");
    if (!ClearMem(&bmpRock1))LogError(L"Error releasing bmpRock1 !");
    if (!ClearMem(&bmpRock2))LogError(L"Error releasing bmpRock2 !");
    if (!ClearMem(&bmpTree1))LogError(L"Error releasing bmpTree1 !");
    if (!ClearMem(&bmpTree2))LogError(L"Error releasing bmpTree2 !");
    if (!ClearMem(&bmpTree3))LogError(L"Error releasing bmpTree3 !");

    if (!ClearMem(&bmpLifePotion))LogError(L"Error releasing bmpLifePotion !");
    if (!ClearMem(&bmpManaPotion))LogError(L"Error releasing bmpManaPotion !");

    for (int i = 0; i < 60; ++i)if (!ClearMem(&bmpEvil1L[i]))LogError(L"Error releasing bmpEvil1L !");
    for (int i = 0; i < 60; ++i)if (!ClearMem(&bmpEvil1R[i]))LogError(L"Error releasing bmpEvil1R !");

    for (int i = 0; i < 4; ++i)if (!ClearMem(&bmpEvil2L[i]))LogError(L"Error releasing bmpEvil2L !");
    for (int i = 0; i < 4; ++i)if (!ClearMem(&bmpEvil2R[i]))LogError(L"Error releasing bmpEvil2R !");

    for (int i = 0; i < 16; ++i)if (!ClearMem(&bmpEvil3L[i]))LogError(L"Error releasing bmpEvil3L !");
    for (int i = 0; i < 16; ++i)if (!ClearMem(&bmpEvil3R[i]))LogError(L"Error releasing bmpEvil3R !");

    for (int i = 0; i < 23; ++i)if (!ClearMem(&bmpEvil4L[i]))LogError(L"Error releasing bmpEvil4L !");
    for (int i = 0; i < 23; ++i)if (!ClearMem(&bmpEvil4R[i]))LogError(L"Error releasing bmpEvil4R !");

    for (int i = 0; i < 25; ++i)if (!ClearMem(&bmpHeroAL[i]))LogError(L"Error releasing bmpHeroAL !");
    for (int i = 0; i < 25; ++i)if (!ClearMem(&bmpHeroAR[i]))LogError(L"Error releasing bmpHeroAR !");

    for (int i = 0; i < 10; ++i)if (!ClearMem(&bmpHeroIdleL[i]))LogError(L"Error releasing bmpHeroIdleL !");
    for (int i = 0; i < 10; ++i)if (!ClearMem(&bmpHeroIdleR[i]))LogError(L"Error releasing bmpHeroIdleR !");

    for (int i = 0; i < 41; ++i)if (!ClearMem(&bmpIntro[i]))LogError(L"Error releasing bmpIntro !");
}
void ErrExit(int what)
{
    MessageBeep(MB_ICONERROR);
    MessageBox(NULL, ErrHandle(what), L"Критична грешка !", MB_OK | MB_APPLMODAL | MB_ICONERROR);

    ReleaseResources();
    std::remove(tmp_file);

    exit(1);
}

void GameOver()
{
    PlaySound(NULL, NULL, NULL);
    KillTimer(bHwnd, bTimer);


    bMsg.message = WM_QUIT;
    bMsg.wParam = 0;
}
void InitGame()
{
    score = 0;
    level = 1;
    wcscpy_s(current_player, L"ONE HERO");

    name_set = false;

}

INT_PTR CALLBACK DlgProc(HWND hwnd, UINT ReceivedMsg, WPARAM wParam, LPARAM lParam)
{
    switch (ReceivedMsg)
    {
    case WM_INITDIALOG:
        SendMessage(hwnd, WM_SETICON, ICON_BIG, (LPARAM)(mainIcon));
        return true;

    case WM_CLOSE:
        EndDialog(hwnd, IDCANCEL);
        break;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case IDCANCEL:
            EndDialog(hwnd, IDCANCEL);
            break;

        case IDOK:
            if (GetDlgItemText(hwnd, IDC_NAME, current_player, 16) < 1)
            {
                if (sound)mciSendString(L"play .\\res\\snd\\exclamation.wav", NULL, NULL, NULL);
                MessageBox(bHwnd, L"Ха, ха, ха, забрави си името !", L"Забраватор !", MB_OK | MB_APPLMODAL | MB_ICONEXCLAMATION);
                wcscpy_s(current_player, L"ONE HERO");
                EndDialog(hwnd, IDCANCEL);
            }
            EndDialog(hwnd, IDOK);
        }
        break;
    }

    return (INT_PTR)(FALSE);
}
LRESULT CALLBACK WinProc(HWND hwnd, UINT ReceivedMsg, WPARAM wParam, LPARAM lParam)
{
    switch (ReceivedMsg)
    {
    case WM_CREATE:
        if (hwnd)
        {
            SetTimer(hwnd, bTimer, 1000, NULL);

            bBar = CreateMenu();
            bMain = CreateMenu();
            bStore = CreateMenu();

            AppendMenu(bBar, MF_POPUP, (UINT_PTR)(bMain), L"Основно меню");
            AppendMenu(bBar, MF_POPUP, (UINT_PTR)(bStore), L"Меню за данни");

            AppendMenu(bMain, MF_STRING, mNew, L"Нова игра");
            AppendMenu(bMain, MF_STRING, mLvl, L"Следващо ниво");
            AppendMenu(bMain, MF_SEPARATOR, NULL, NULL);
            AppendMenu(bMain, MF_STRING, mExit, L"Изход от играта");

            AppendMenu(bStore, MF_STRING, mSave, L"Запази игра");
            AppendMenu(bStore, MF_STRING, mLoad, L"Зареди игра");
            AppendMenu(bStore, MF_SEPARATOR, NULL, NULL);
            AppendMenu(bStore, MF_STRING, mHoF, L"Зала на славата");

            SetMenu(hwnd, bBar);
            InitGame();
        }
        break;

    case WM_CLOSE:
        pause = true;
        if (sound)mciSendString(L" play .\\res\\snd\\exclamation.wav", NULL, NULL, NULL);
        if (MessageBox(hwnd, L"Ако излезеш, губиш тази игра !\n\nНаистина ли излизаш ?", L"Изход !",
            MB_YESNO | MB_APPLMODAL | MB_ICONQUESTION) == IDNO)
        {
            pause = false;
            break;
        }
        GameOver();
        break;

    case WM_PAINT:
        PaintDC = BeginPaint(hwnd, &bPaint);
        FillRect(PaintDC, &bPaint.rcPaint, CreateSolidBrush(RGB(20, 20, 20)));
        EndPaint(hwnd, &bPaint);
        break;

    case WM_TIMER:
        if (pause)break;
        secs--;
        mins = secs / 60;
        break;

    case WM_SETCURSOR:
        GetCursorPos(&cur_pos);
        ScreenToClient(hwnd, &cur_pos);
        if (LOWORD(lParam) == HTCLIENT)
        {
            if (!in_client)
            {
                in_client = true;
                pause = false;
            }

            if (cur_pos.y <= 50)
            {
                if (cur_pos.x >= b1Rect.left && cur_pos.x <= b1Rect.right)
                {
                    if (!b1Hglt)
                    {
                        if (sound)mciSendString(L"play .\\res\\snd\\click.wav", NULL, NULL, NULL);
                        b1Hglt = true;
                        b2Hglt = false;
                        b3Hglt = false;
                    }

                }
                else if (cur_pos.x >= b2Rect.left && cur_pos.x <= b2Rect.right)
                {
                    if (!b2Hglt)
                    {
                        if (sound)mciSendString(L"play .\\res\\snd\\click.wav", NULL, NULL, NULL);
                        b1Hglt = false;
                        b2Hglt = true;
                        b3Hglt = false;
                    }

                }
                else if (cur_pos.x >= b3Rect.left && cur_pos.x <= b3Rect.right)
                {
                    if (!b3Hglt)
                    {
                        if (sound)mciSendString(L"play .\\res\\snd\\click.wav", NULL, NULL, NULL);
                        b1Hglt = false;
                        b2Hglt = false;
                        b3Hglt = true;
                    }

                }

                SetCursor(outCursor);
                return true;
            }
            else
            {
                if (b1Hglt || b2Hglt || b3Hglt)
                {
                    if (sound)mciSendString(L"play .\\res\\snd\\click.wav", NULL, NULL, NULL);
                    b1Hglt = false;
                    b2Hglt = false;
                    b3Hglt = false;

                }
            }

            SetCursor(mainCursor);

            return true;
        }
        else
        {
            if (in_client)
            {
                in_client = false;
                pause = true;
            }

            if (b1Hglt || b2Hglt || b3Hglt)
            {
                if (sound)mciSendString(L"play .\\res\\snd\\click.wav", NULL, NULL, NULL);
                b1Hglt = false;
                b2Hglt = false;
                b3Hglt = false;

            }

            SetCursor(LoadCursor(NULL, IDC_ARROW));

            return true;
        }
        break;

    case WM_COMMAND:
        switch (LOWORD(wParam))
        {
        case mNew:
            pause = true;
            if (sound)mciSendString(L" play .\\res\\snd\\exclamation.wav", NULL, NULL, NULL);
            if (MessageBox(hwnd, L"Ако рестартирш, губиш тази игра !\n\nНаистина ли рестартираш ?", L"Рестарт !",
                MB_YESNO | MB_APPLMODAL | MB_ICONQUESTION) == IDNO)
            {
                pause = false;
                break;
            }
            InitGame();
            break;
            


        case mExit:
            SendMessage(hwnd, WM_CLOSE, NULL, NULL);
            break;



        }
        break;


    case WM_KEYDOWN:
        switch (wParam)
        {
        case VK_UP:
            Field.dir = dirs::up;
            Field.MoveViewPort(5.0f);
            break;

        case VK_DOWN:
            Field.dir = dirs::down;
            Field.MoveViewPort(5.0f);
            break;

        case VK_LEFT:
            Field.dir = dirs::left;
            Field.MoveViewPort(5.0f);
            break;

        case VK_RIGHT:
            Field.dir = dirs::right;
            Field.MoveViewPort(5.0f);
            break;


        }

    default: return DefWindowProc(hwnd, ReceivedMsg, wParam, lParam);
    }

    return (LRESULT)(FALSE);
}

void CreateResources()
{
    setlocale(LC_ALL, "");

    int result{ 0 };
    CheckFile(Ltmp_file, &result);
    if (result == FILE_EXIST)ErrExit(eStarted);
    else
    {
        std::wofstream started(Ltmp_file);
        started << L"Game started at: " << std::chrono::system_clock::now();
        started.close();
    }

    int win_x = GetSystemMetrics(SM_CXSCREEN) / 2 - (int)(scr_width / 2.0f);
    int win_y = 50;

    if (GetSystemMetrics(SM_CXSCREEN) < win_x + (int)(scr_width) || GetSystemMetrics(SM_CYSCREEN) < win_y + (int)(scr_height))
        ErrExit(eScreen);

    mainIcon = (HICON)(LoadImage(NULL, L".\\res\\main.ico", IMAGE_ICON, 255, 255, LR_LOADFROMFILE));
    if (!mainIcon)ErrExit(eIcon);

    mainCursor = LoadCursorFromFileW(L".\\res\\main.ani");
    outCursor = LoadCursorFromFileW(L".\\res\\out.ani");

    bWinClass.lpszClassName = bWinClassName;
    bWinClass.hInstance = bIns;
    bWinClass.lpfnWndProc = WinProc;
    bWinClass.hbrBackground = CreateSolidBrush(RGB(10, 10, 10));
    bWinClass.hIcon = mainIcon;
    bWinClass.hCursor = mainCursor;
    bWinClass.style = CS_DROPSHADOW;

    if (!RegisterClass(&bWinClass))ErrExit(eClass);

    bHwnd = CreateWindow(bWinClassName, L"Епична битка !", WS_CAPTION | WS_SYSMENU, win_x, win_y, (int)(scr_width), 
        (int)(scr_height), NULL, NULL, bIns, NULL);
    if (!bHwnd)ErrExit(eWindow);
    else
    {
        ShowWindow(bHwnd, SW_SHOWDEFAULT);

        HRESULT hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &iFactory);

        if (hr != S_OK)
        {
            LogError(L"Error creating D2D1 Factory !");
            ErrExit(eD2D);
        }

        if (iFactory)
        {
            hr = iFactory->CreateHwndRenderTarget(D2D1::RenderTargetProperties(), D2D1::HwndRenderTargetProperties(bHwnd,
                D2D1::SizeU((UINT32)(scr_width), (UINT32)(scr_height))), &Draw);
            if (hr != S_OK)
            {
                LogError(L"Error creating D2D1 HwndRenderTarget !");
                ErrExit(eD2D);
            }
        }

        if (Draw)
        {
            D2D1_GRADIENT_STOP gStops[2]{};
            ID2D1GradientStopCollection* gColl = nullptr;

            gStops[0].position = 0;
            gStops[0].color = D2D1::ColorF(D2D1::ColorF::AliceBlue);
            gStops[1].position = 1.0f;
            gStops[1].color = D2D1::ColorF(D2D1::ColorF::MediumPurple);

            hr = Draw->CreateGradientStopCollection(gStops, 2, &gColl);
            if (hr != S_OK)
            {
                LogError(L"Error creating D2D1 GradientStopCollection !");
                ErrExit(eD2D);
            }
            if (gColl)
            {
                hr = Draw->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(b1Rect.left +
                        (b1Rect.right - b1Rect.left) / 2, 25.0f), D2D1::Point2F(0, 0), (b1Rect.right - b1Rect.left) / 2, 25.0f),
                        gColl, &b1BckgBrush);
                hr = Draw->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(b2Rect.left +
                    (b2Rect.right - b2Rect.left) / 2, 25.0f), D2D1::Point2F(0, 0), (b2Rect.right - b2Rect.left) / 2, 25.0f),
                    gColl, &b2BckgBrush);
                hr = Draw->CreateRadialGradientBrush(D2D1::RadialGradientBrushProperties(D2D1::Point2F(b3Rect.left +
                    (b3Rect.right - b3Rect.left) / 2, 25.0f), D2D1::Point2F(0, 0), (b3Rect.right - b3Rect.left) / 2, 25.0f),
                    gColl, &b3BckgBrush);

                if (hr != S_OK)
                {
                    LogError(L"Error creating D2D1 ButtonBckgBrushes !");
                    ErrExit(eD2D);
                }

                ClearMem(&gColl);
            }

            hr = Draw->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Green), &txtBrush);
            hr = Draw->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::Gold), &hgltBrush);
            hr = Draw->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::DarkSlateGray), &inactBrush);
            hr = Draw->CreateSolidColorBrush(D2D1::ColorF(D2D1::ColorF::BurlyWood), &statusBckgBrush);
            if (hr != S_OK)
            {
                LogError(L"Error creating D2D1 Text Brushes !");
                ErrExit(eD2D);
            }

            /////////////////////////////////////////////////////////

            bmpBlueHouse = Load(L".\\res\\img\\field\\bluehouse.png", Draw);
            if (!bmpBlueHouse)
            {
                LogError(L"Error loading bmpBlueHouse !");
                ErrExit(eD2D);
            }
            bmpRedHouse = Load(L".\\res\\img\\field\\redhouse.png", Draw);
            if (!bmpRedHouse)
            {
                LogError(L"Error loading bmpRedHouse !");
                ErrExit(eD2D);
            }
            bmpGreenHouse = Load(L".\\res\\img\\field\\greenhouse.png", Draw);
            if (!bmpGreenHouse)
            {
                LogError(L"Error loading bmpGreenHouse !");
                ErrExit(eD2D);
            }
            bmpYellowHouse = Load(L".\\res\\img\\field\\yellowhouse.png", Draw);
            if (!bmpYellowHouse)
            {
                LogError(L"Error loading bmpYellowHouse !");
                ErrExit(eD2D);
            }
            bmpPurpleHouse = Load(L".\\res\\img\\field\\purplehouse.png", Draw);
            if (!bmpPurpleHouse)
            {
                LogError(L"Error loading bmpPurpleHouse !");
                ErrExit(eD2D);
            }
            bmpBrownHouse = Load(L".\\res\\img\\field\\brownhouse.png", Draw);
            if (!bmpBrownHouse)
            {
                LogError(L"Error loading bmpBrownHouse !");
                ErrExit(eD2D);
            }

            bmpRIP = Load(L".\\res\\img\\field\\rip.png", Draw);
            if (!bmpRIP)
            {
                LogError(L"Error loading bmpRIP !");
                ErrExit(eD2D);
            }

            bmpLifePotion = Load(L".\\res\\img\\field\\LifePotion.png", Draw);
            if (!bmpLifePotion)
            {
                LogError(L"Error loading bmpLifePotion !");
                ErrExit(eD2D);
            }
            bmpManaPotion = Load(L".\\res\\img\\field\\ManaPotion.png", Draw);
            if (!bmpManaPotion)
            {
                LogError(L"Error loading bmpManaPotion !");
                ErrExit(eD2D);
            }

            bmpGrass1 = Load(L".\\res\\img\\field\\grass1.png", Draw);
            if (!bmpGrass1)
            {
                LogError(L"Error loading bmpGrass1 !");
                ErrExit(eD2D);
            }
            bmpGrass2 = Load(L".\\res\\img\\field\\grass2.png", Draw);
            if (!bmpGrass2)
            {
                LogError(L"Error loading bmpGrass2 !");
                ErrExit(eD2D);
            }
            bmpDirt = Load(L".\\res\\img\\field\\dirt.png", Draw);
            if (!bmpDirt)
            {
                LogError(L"Error loading bmpDirt !");
                ErrExit(eD2D);
            }
            bmpPath = Load(L".\\res\\img\\field\\path.png", Draw);
            if (!bmpPath)
            {
                LogError(L"Error loading bmpPath !");
                ErrExit(eD2D);
            }
            bmpWater = Load(L".\\res\\img\\field\\water.png", Draw);
            if (!bmpWater)
            {
                LogError(L"Error loading bmpWater !");
                ErrExit(eD2D);
            }
            bmpTree1 = Load(L".\\res\\img\\field\\tree1.png", Draw);
            if (!bmpTree1)
            {
                LogError(L"Error loading bmpTree1 !");
                ErrExit(eD2D);
            }
            bmpTree2 = Load(L".\\res\\img\\field\\tree2.png", Draw);
            if (!bmpTree2)
            {
                LogError(L"Error loading bmpTree2 !");
                ErrExit(eD2D);
            }
            bmpTree3 = Load(L".\\res\\img\\field\\tree3.png", Draw);
            if (!bmpTree3)
            {
                LogError(L"Error loading bmpTree3 !");
                ErrExit(eD2D);
            }
            bmpRock1 = Load(L".\\res\\img\\field\\rock1.png", Draw);
            if (!bmpRock1)
            {
                LogError(L"Error loading bmpRock1 !");
                ErrExit(eD2D);
            }
            bmpRock2 = Load(L".\\res\\img\\field\\rock2.png", Draw);
            if (!bmpRock2)
            {
                LogError(L"Error loading bmpRock2 !");
                ErrExit(eD2D);
            }

            for (int i = 0; i < 60; ++i)
            {
                wchar_t name[100]{ L".\\res\\img\\evils\\1\\l\\0" };
                wchar_t add[5]{ L"\0" };

                if (i < 10)wcscat_s(name, L"0");
                wsprintf(add, L"%d", i);
                wcscat_s(name, add);
                wcscat_s(name, L".png");

                bmpEvil1L[i] = Load(name, Draw);
                if (!bmpEvil1L)
                {
                    LogError(L"Error loading bmpEvil1L !");
                    ErrExit(eD2D);
                }
            }
            for (int i = 0; i < 60; ++i)
            {
                wchar_t name[100]{ L".\\res\\img\\evils\\1\\r\\0" };
                wchar_t add[5]{ L"\0" };

                if (i < 10)wcscat_s(name, L"0");
                wsprintf(add, L"%d", i);
                wcscat_s(name, add);
                wcscat_s(name, L".png");

                bmpEvil1R[i] = Load(name, Draw);
                if (!bmpEvil1R)
                {
                    LogError(L"Error loading bmpEvil1R !");
                    ErrExit(eD2D);
                }
            }

            for (int i = 0; i < 4; ++i)
            {
                wchar_t name[100]{ L".\\res\\img\\evils\\2\\l\\0" };
                wchar_t add[5]{ L"\0" };

                wsprintf(add, L"%d", i);
                wcscat_s(name, add);
                wcscat_s(name, L".png");

                bmpEvil2L[i] = Load(name, Draw);
                if (!bmpEvil2L)
                {
                    LogError(L"Error loading bmpEvil2L !");
                    ErrExit(eD2D);
                }
            }
            for (int i = 0; i < 4; ++i)
            {
                wchar_t name[100]{ L".\\res\\img\\evils\\2\\r\\0" };
                wchar_t add[5]{ L"\0" };

                wsprintf(add, L"%d", i);
                wcscat_s(name, add);
                wcscat_s(name, L".png");

                bmpEvil2R[i] = Load(name, Draw);
                if (!bmpEvil2R)
                {
                    LogError(L"Error loading bmpEvil2R !");
                    ErrExit(eD2D);
                }
            }

            for (int i = 0; i < 16; ++i)
            {
                wchar_t name[100]{ L".\\res\\img\\evils\\3\\l\\0" };
                wchar_t add[5]{ L"\0" };

                if (i < 10)wcscat_s(name, L"0");
                wsprintf(add, L"%d", i);
                wcscat_s(name, add);
                wcscat_s(name, L".png");

                bmpEvil3L[i] = Load(name, Draw);
                if (!bmpEvil3L)
                {
                    LogError(L"Error loading bmpEvil3L !");
                    ErrExit(eD2D);
                }
            }
            for (int i = 0; i < 16; ++i)
            {
                wchar_t name[100]{ L".\\res\\img\\evils\\3\\r\\0" };
                wchar_t add[5]{ L"\0" };

                if (i < 10)wcscat_s(name, L"0");
                wsprintf(add, L"%d", i);
                wcscat_s(name, add);
                wcscat_s(name, L".png");

                bmpEvil3R[i] = Load(name, Draw);
                if (!bmpEvil3R)
                {
                    LogError(L"Error loading bmpEvil3R !");
                    ErrExit(eD2D);
                }
            }

            for (int i = 0; i < 23; ++i)
            {
                wchar_t name[100]{ L".\\res\\img\\evils\\4\\l\\0" };
                wchar_t add[5]{ L"\0" };

                if (i < 10)wcscat_s(name, L"0");
                wsprintf(add, L"%d", i);
                wcscat_s(name, add);
                wcscat_s(name, L".png");

                bmpEvil4L[i] = Load(name, Draw);
                if (!bmpEvil4L)
                {
                    LogError(L"Error loading bmpEvil4L !");
                    ErrExit(eD2D);
                }
            }
            for (int i = 0; i < 23; ++i)
            {
                wchar_t name[100]{ L".\\res\\img\\evils\\4\\r\\0" };
                wchar_t add[5]{ L"\0" };

                if (i < 10)wcscat_s(name, L"0");
                wsprintf(add, L"%d", i);
                wcscat_s(name, add);
                wcscat_s(name, L".png");

                bmpEvil4R[i] = Load(name, Draw);
                if (!bmpEvil4R)
                {
                    LogError(L"Error loading bmpEvil4R !");
                    ErrExit(eD2D);
                }
            }

            for (int i = 0; i < 25; ++i)
            {
                wchar_t name[100]{ L".\\res\\img\\hero\\a_l\\0" };
                wchar_t add[5]{ L"\0" };

                if (i < 10)wcscat_s(name, L"0");
                wsprintf(add, L"%d", i);
                wcscat_s(name, add);
                wcscat_s(name, L".png");

                bmpHeroAL[i] = Load(name, Draw);
                if (!bmpHeroAL)
                {
                    LogError(L"Error loading bmpHeroAL !");
                    ErrExit(eD2D);
                }
            }
            for (int i = 0; i < 25; ++i)
            {
                wchar_t name[100]{ L".\\res\\img\\hero\\a_r\\0" };
                wchar_t add[5]{ L"\0" };

                if (i < 10)wcscat_s(name, L"0");
                wsprintf(add, L"%d", i);
                wcscat_s(name, add);
                wcscat_s(name, L".png");

                bmpHeroAR[i] = Load(name, Draw);
                if (!bmpHeroAR)
                {
                    LogError(L"Error loading bmpHeroAR !");
                    ErrExit(eD2D);
                }
            }

            for (int i = 0; i < 10; ++i)
            {
                wchar_t name[100]{ L".\\res\\img\\hero\\id_l\\0" };
                wchar_t add[5]{ L"\0" };

                wsprintf(add, L"%d", i);
                wcscat_s(name, add);
                wcscat_s(name, L".png");

                bmpHeroIdleL[i] = Load(name, Draw);
                if (!bmpHeroIdleL)
                {
                    LogError(L"Error loading bmpHeroIdleL !");
                    ErrExit(eD2D);
                }
            }
            for (int i = 0; i < 10; ++i)
            {
                wchar_t name[100]{ L".\\res\\img\\hero\\id_r\\0" };
                wchar_t add[5]{ L"\0" };

                wsprintf(add, L"%d", i);
                wcscat_s(name, add);
                wcscat_s(name, L".png");

                bmpHeroIdleR[i] = Load(name, Draw);
                if (!bmpHeroIdleR)
                {
                    LogError(L"Error loading bmpHeroIdleL !");
                    ErrExit(eD2D);
                }
            }

            for (int i = 0; i < 41; ++i)
            {
                wchar_t name[100]{ L".\\res\\img\\intro\\0" };
                wchar_t add[5]{ L"\0" };

                if (i < 10)wcscat_s(name, L"0");
                wsprintf(add, L"%d", i);
                wcscat_s(name, add);
                wcscat_s(name, L".png");

                bmpIntro[i] = Load(name, Draw);
                if (!bmpIntro)
                {
                    LogError(L"Error loading bmpIntro !");
                    ErrExit(eD2D);
                }
            }
        }

        hr = DWriteCreateFactory(DWRITE_FACTORY_TYPE_SHARED, __uuidof(IDWriteFactory), reinterpret_cast<IUnknown**>(&iWriteFactory));
        if (hr != S_OK)
        {
            LogError(L"Error creating D2D1 WriteFactory !");
            ErrExit(eD2D);
        }

        if (iWriteFactory)
        {
            hr = iWriteFactory->CreateTextFormat(L"GNABRI", NULL, DWRITE_FONT_WEIGHT_EXTRA_BLACK, DWRITE_FONT_STYLE_OBLIQUE,
                DWRITE_FONT_STRETCH_NORMAL, 16, L"", &nrmTextFormat);
            hr = iWriteFactory->CreateTextFormat(L"GNABRI", NULL, DWRITE_FONT_WEIGHT_EXTRA_BLACK, DWRITE_FONT_STYLE_OBLIQUE,
                DWRITE_FONT_STRETCH_NORMAL, 24, L"", &midTextFormat);
            hr = iWriteFactory->CreateTextFormat(L"GNABRI", NULL, DWRITE_FONT_WEIGHT_EXTRA_BLACK, DWRITE_FONT_STYLE_OBLIQUE,
                DWRITE_FONT_STRETCH_NORMAL, 72, L"", &bigTextFormat);
        }

    }

    wchar_t start_text[35] = L"ЕПИЧНА БИТКА !\n\n     dev. Daniel !";

    if (Draw && bigTextFormat && txtBrush && hgltBrush)
    {
        float txt_x = 100.0f;
        float txt_y = 200.0f;
        int intro_frame = 0;

        for (int i = 0; i <= 100; ++i)
        {
            Draw->BeginDraw();
            Draw->DrawBitmap(bmpIntro[intro_frame], D2D1::RectF(0, 0, scr_width, scr_height));
            ++intro_frame;
            if (intro_frame > 40)intro_frame = 0;

            if (Randerer(0, 2) == 1)
            {
                Draw->DrawTextW(start_text, 35, bigTextFormat, D2D1::RectF(txt_x, txt_y, scr_width, scr_height), hgltBrush);
                Draw->EndDraw();
                PlaySound(L".\\res\\snd\\buzz.wav", NULL, SND_ASYNC);
                Sleep(60);
            }
            else
            {
                Draw->DrawTextW(start_text, 35, bigTextFormat, D2D1::RectF(txt_x, txt_y, scr_width, scr_height), inactBrush);
                Draw->EndDraw();
                Sleep(50);
            }
        }

        Draw->BeginDraw();
        Draw->DrawBitmap(bmpIntro[intro_frame], D2D1::RectF(0, 0, scr_width, scr_height));
        Draw->DrawTextW(start_text, 35, bigTextFormat, D2D1::RectF(txt_x, txt_y, scr_width, scr_height), hgltBrush);
        Draw->EndDraw();
        PlaySound(L".\\res\\snd\\clash.wav", NULL, SND_SYNC);
    }
}

////////////////////////////////////////////////////


int APIENTRY wWinMain(_In_ HINSTANCE hInstance, _In_opt_ HINSTANCE hPrevInstance, _In_ LPWSTR lpCmdLine, _In_ int nCmdShow)
{
    bIns = hInstance;
    if (!bIns)ErrExit(eClass);

    CreateResources();


    while (bMsg.message != WM_QUIT)
    {
        if ((bRet = PeekMessage(&bMsg, bHwnd, NULL, NULL, PM_REMOVE)) != 0)
        {
            if (bRet == -1)ErrExit(eMsg);

            TranslateMessage(&bMsg);
            DispatchMessage(&bMsg);
        }
        if (pause)
        {
            if (show_help)continue;
            
            static int in_frame = 0;

            Draw->BeginDraw();
            if (txtBrush && bigTextFormat)
            {
                Draw->DrawBitmap(bmpIntro[in_frame], D2D1::RectF(0, 0, scr_width, scr_height));
                ++in_frame;
                if (in_frame > 40)in_frame = 0;
                Draw->DrawText(L"ПАУЗА", 6, bigTextFormat, D2D1::RectF(scr_width / 2 - 100.0f, scr_height / 2 - 50.0f, scr_width,
                    scr_height), txtBrush);
                Draw->EndDraw();
                continue;
            }
        }

        ///////////////////////////////////////////////////








        // DRAW THINGS **********************************

        Draw->BeginDraw();
        Draw->Clear(D2D1::ColorF(D2D1::ColorF::AliceBlue));
        if (txtBrush && hgltBrush && inactBrush && nrmTextFormat && midTextFormat && bigTextFormat && b1BckgBrush
            && b2BckgBrush && statusBckgBrush)
        {
            Draw->FillRectangle(D2D1::RectF(0, 0, scr_width, 50.0f), statusBckgBrush);
            Draw->FillRoundedRectangle(D2D1::RoundedRect(b1Rect, 10.0f, 15.0f), b1BckgBrush);
            Draw->FillRoundedRectangle(D2D1::RoundedRect(b2Rect, 10.0f, 15.0f), b2BckgBrush);
            Draw->FillRoundedRectangle(D2D1::RoundedRect(b3Rect, 10.0f, 15.0f), b3BckgBrush);

            if (name_set)Draw->DrawTextW(L"ИМЕ НА ГЕРОЙ", 13, nrmTextFormat, b1TxtRect, inactBrush);
            else
            {
                if (b1Hglt)Draw->DrawTextW(L"ИМЕ НА ГЕРОЙ", 13, nrmTextFormat, b1TxtRect, hgltBrush);
                else Draw->DrawTextW(L"ИМЕ НА ГЕРОЙ", 13, nrmTextFormat, b1TxtRect, txtBrush);
            }

            if (b2Hglt)Draw->DrawTextW(L"ЗВУЦИ ON / OFF", 15, nrmTextFormat, b2TxtRect, hgltBrush);
            else Draw->DrawTextW(L"ЗВУЦИ ON / OFF", 15, nrmTextFormat, b2TxtRect, txtBrush);

            if (b3Hglt)Draw->DrawTextW(L"ПОМОЩ ЗА ИГРАТА", 16, nrmTextFormat, b3TxtRect, hgltBrush);
            else Draw->DrawTextW(L"ПОМОЩ ЗА ИГРАТА", 16, nrmTextFormat, b3TxtRect, txtBrush);
        }

        
        for (int i = 0; i < MAX_COLS * MAX_ROWS; ++i)
        {
            int acol = Field.ViewPort[i].col;
            int arow = Field.ViewPort[i].row;

            switch (Field.FieldArray[acol][arow]->type)
            {
            case tiles::grass1:
                Draw->DrawBitmap(bmpGrass1, D2D1::RectF(Field.FieldArray[acol][arow]->start.x, Field.FieldArray[acol][arow]->start.y,
                    Field.FieldArray[acol][arow]->end.x, Field.FieldArray[acol][arow]->end.y));
                break;

            case tiles::grass2:
                Draw->DrawBitmap(bmpGrass2, D2D1::RectF(Field.FieldArray[acol][arow]->start.x, Field.FieldArray[acol][arow]->start.y,
                    Field.FieldArray[acol][arow]->end.x, Field.FieldArray[acol][arow]->end.y));
                break;

            case tiles::dirt:
                Draw->DrawBitmap(bmpDirt, D2D1::RectF(Field.FieldArray[acol][arow]->start.x, Field.FieldArray[acol][arow]->start.y,
                    Field.FieldArray[acol][arow]->end.x, Field.FieldArray[acol][arow]->end.y));
                break;

            case tiles::path:
                Draw->DrawBitmap(bmpPath, D2D1::RectF(Field.FieldArray[acol][arow]->start.x, Field.FieldArray[acol][arow]->start.y,
                    Field.FieldArray[acol][arow]->end.x, Field.FieldArray[acol][arow]->end.y));
                break;

            case tiles::water:
                Draw->DrawBitmap(bmpWater, D2D1::RectF(Field.FieldArray[acol][arow]->start.x, Field.FieldArray[acol][arow]->start.y,
                    Field.FieldArray[acol][arow]->end.x, Field.FieldArray[acol][arow]->end.y));
                break;
            }
        }

        /////////////////////////////////////////////////////////////////////

        Draw->EndDraw();
    }


    ReleaseResources();
    std::remove(tmp_file);

    return (int) bMsg.wParam;
}