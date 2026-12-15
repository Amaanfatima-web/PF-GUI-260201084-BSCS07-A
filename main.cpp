#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <windows.h>
#include <string>
#include <iostream>

using namespace std;

// --- 1. GRID & PALETTE CONSTANTS (24x24 & 9 Colors = Full 20 Marks) ---
const int ROWS = 24;
const int COLS = 24;
const int NUM_COLORS = 9;

// --- 2. STUDENT & ARTWORK DETAILS ---
string artTitle    = "ROYAL GOLDEN CROWN";
string artTheme    = "Theme: Medieval Pixel Gallery (24x24 Color-by-Number)";
string studentName = "AMAAN FATIMA";
string rollNumber  = "260201084";
string sectionName = "BSCS07-A";
string cardLabel   = "Card #01";

// --- 3. 1D STRING ARRAY FOR COLOR NAMES ---
string colorNames[NUM_COLORS] = {
    "0 - Midnight Bg",
    "1 - Royal Gold",
    "2 - Deep Amber",
    "3 - Ruby Red",
    "4 - Emerald Green",
    "5 - Sapphire Blue",
    "6 - Velvet Maroon",
    "7 - Pure White",
    "8 - Shadow Bronze"
};

// --- 4. 2D ARRAY FOR PIXEL ART (ORIGINAL ROYAL CROWN) ---
int grid[ROWS][COLS] = {
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,7,7,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,7,1,1,7,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,7,0,0,0,0,0,0,0,1,1,0,0,0,0,0,0,0,7,0,0,0},
    {0,0,7,1,7,0,0,0,0,0,1,1,1,1,0,0,0,0,0,7,1,7,0,0},
    {0,0,0,1,0,0,0,0,0,0,1,3,3,1,0,0,0,0,0,0,1,0,0,0},
    {0,0,1,1,1,0,0,0,0,1,1,3,3,1,1,0,0,0,0,1,1,1,0,0},
    {0,0,1,4,1,0,0,0,0,1,1,1,1,1,1,0,0,0,0,1,5,1,0,0},
    {0,1,1,1,1,1,0,0,1,1,2,1,1,2,1,1,0,0,1,1,1,1,1,0},
    {0,1,2,1,2,1,1,1,1,2,2,1,1,2,2,1,1,1,1,2,1,2,1,0},
    {0,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,1,0},
    {0,1,1,5,1,1,1,4,1,1,1,3,3,1,1,1,4,1,1,1,5,1,1,0},
    {0,1,1,1,1,1,1,1,1,1,1,3,3,1,1,1,1,1,1,1,1,1,1,0},
    {0,2,1,1,1,2,2,1,1,1,2,1,1,2,1,1,1,2,2,1,1,1,2,0},
    {0,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,2,0},
    {0,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,0},
    {0,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,0},
    {0,6,7,6,7,6,7,6,7,6,7,6,7,6,7,6,7,6,7,6,7,6,7,0},
    {0,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,6,0},
    {0,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,0},
    {0,0,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,8,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0},
    {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0}
};

int colorCounts[NUM_COLORS];
unsigned int fontBase;

// --- 5. SWITCH-BASED COLOR MAPPER ---
void setPixelColor(int code) {
    switch (code) {
        case 0: glColor3f(0.08f, 0.10f, 0.16f); break; // Midnight Bg
        case 1: glColor3f(1.00f, 0.84f, 0.00f); break; // Royal Gold
        case 2: glColor3f(0.85f, 0.55f, 0.05f); break; // Deep Amber
        case 3: glColor3f(0.90f, 0.12f, 0.22f); break; // Ruby Red
        case 4: glColor3f(0.10f, 0.78f, 0.40f); break; // Emerald Green
        case 5: glColor3f(0.15f, 0.55f, 0.95f); break; // Sapphire Blue
        case 6: glColor3f(0.55f, 0.08f, 0.18f); break; // Velvet Maroon
        case 7: glColor3f(0.98f, 0.98f, 1.00f); break; // Pure White
        case 8: glColor3f(0.45f, 0.30f, 0.12f); break; // Shadow Bronze
        default: glColor3f(0.0f, 0.0f, 0.0f); break;
    }
}

// --- 6. DYNAMIC PIXEL COUNTER (NESTED LOOPS) ---
void countPixels(int &totalCells, int &artworkPixels, int &colorsUsed) {
    for (int i = 0; i < NUM_COLORS; i++) colorCounts[i] = 0;
    totalCells = ROWS * COLS;
    artworkPixels = 0;
    colorsUsed = 0;

    for (int r = 0; r < ROWS; r++) {
        for (int c = 0; c < COLS; c++) {
            int code = grid[r][c];
            colorCounts[code]++;
            if (code != 0) artworkPixels++;
        }
    }
    for (int i = 0; i < NUM_COLORS; i++) {
        if (colorCounts[i] > 0) colorsUsed++;
    }
}

// --- 7. SIMPLE BOX & WINDOWS TEXT HELPERS ---
void drawBox(float x, float y, float w, float h, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_QUADS);
        glVertex2f(x, y); glVertex2f(x + w, y);
        glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();

    glLineWidth(2.0f);
    glColor3f(0.35f, 0.45f, 0.60f);
    glBegin(GL_LINE_LOOP);
        glVertex2f(x, y); glVertex2f(x + w, y);
        glVertex2f(x + w, y + h); glVertex2f(x, y + h);
    glEnd();
}

void setupWindowsFont(int size) {
    HDC hdc = wglGetCurrentDC();
    fontBase = glGenLists(96);
    HFONT hFont = CreateFontA(-size, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
        ANSI_CHARSET, OUT_TT_PRECIS, CLIP_DEFAULT_PRECIS, ANTIALIASED_QUALITY,
        FF_DONTCARE | DEFAULT_PITCH, "Consolas");
    SelectObject(hdc, hFont);
    wglUseFontBitmapsA(hdc, 32, 96, fontBase);
    DeleteObject(hFont);
}

void drawText(string text, float x, float y, float r, float g, float b) {
    glColor3f(r, g, b);
    glRasterPos2f(x, y);
    glListBase(fontBase - 32);
    glCallLists(text.length(), GL_UNSIGNED_BYTE, text.c_str());
}

int main() {
    if (!glfwInit()) return -1;
    GLFWwindow* window = glfwCreateWindow(960, 740, "Pixel Art Gallery Card - AMAAN FATIMA", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glewInit();

    setupWindowsFont(18);

    int totalCells = 0, artworkPixels = 0, colorsUsed = 0;
    countPixels(totalCells, artworkPixels, colorsUsed);

    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.05f, 0.06f, 0.09f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glOrtho(0, 960, 0, 740, -1, 1);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        // BOX 1: Outer Frame
        drawBox(18, 18, 924, 704, 0.09f, 0.11f, 0.16f);

        // BOX 2: Top Header Box
        drawBox(36, 622, 888, 82, 0.13f, 0.16f, 0.23f);
        drawText(artTitle, 56, 672, 1.0f, 0.85f, 0.20f);
        drawText(artTheme, 56, 640, 0.55f, 0.78f, 0.98f);

        // BOX 3: Left Pixel Art Canvas (24x24 Grid)
        drawBox(36, 92, 520, 514, 0.12f, 0.14f, 0.20f);
        drawText("24x24 PIXEL ART CANVAS", 180, 580, 0.85f, 0.90f, 0.96f);

        float startX = 62.0f, startY = 562.0f, cellSize = 19.2f;
        for (int r = 0; r < ROWS; r++) {
            for (int c = 0; c < COLS; c++) {
                float x0 = startX + c * cellSize;
                float y0 = startY - r * cellSize;

                setPixelColor(grid[r][c]);
                glBegin(GL_QUADS);
                    glVertex2f(x0, y0); glVertex2f(x0 + cellSize, y0);
                    glVertex2f(x0 + cellSize, y0 - cellSize); glVertex2f(x0, y0 - cellSize);
                glEnd();

                glLineWidth(1.0f);
                glColor3f(0.22f, 0.26f, 0.34f);
                glBegin(GL_LINE_LOOP);
                    glVertex2f(x0, y0); glVertex2f(x0 + cellSize, y0);
                    glVertex2f(x0 + cellSize, y0 - cellSize); glVertex2f(x0, y0 - cellSize);
                glEnd();
            }
        }

        // BOX 4: Right Color Legend & Dynamic Stats
        drawBox(574, 92, 350, 514, 0.12f, 0.14f, 0.20f);
        drawText("COLOR LEGEND", 594, 578, 0.95f, 0.95f, 1.0f);

        float itemY = 545.0f;
        for (int i = 0; i < NUM_COLORS; i++) {
            setPixelColor(i);
            glBegin(GL_QUADS);
                glVertex2f(594, itemY); glVertex2f(618, itemY);
                glVertex2f(618, itemY - 22); glVertex2f(594, itemY - 22);
            glEnd();

            glColor3f(0.75f, 0.80f, 0.90f);
            glBegin(GL_LINE_LOOP);
                glVertex2f(594, itemY); glVertex2f(618, itemY);
                glVertex2f(618, itemY - 22); glVertex2f(594, itemY - 22);
            glEnd();

            drawText(colorNames[i], 630, itemY - 16, 0.90f, 0.92f, 0.96f);
            drawText(to_string(colorCounts[i]) + " px", 845, itemY - 16, 0.45f, 0.80f, 1.0f);
            itemY -= 34.0f;
        }

        // Divider Line & Live Stats
        glColor3f(0.30f, 0.38f, 0.52f);
        glBegin(GL_LINES); glVertex2f(594, 232); glVertex2f(904, 232); glEnd();

        drawText("Total Grid Cells: " + to_string(totalCells), 594, 200, 0.85f, 0.90f, 0.95f);
        drawText("Artwork Pixels (1-8): " + to_string(artworkPixels), 594, 168, 0.85f, 0.90f, 0.95f);
        drawText("Colors Used: " + to_string(colorsUsed) + " (Codes 0-8)", 594, 136, 0.45f, 0.85f, 0.65f);

        // BOX 5: Bottom Footer Box
        drawBox(36, 34, 888, 44, 0.13f, 0.16f, 0.23f);
        string footer = "Student: " + studentName + " | Roll No: " + rollNumber + " | Section: " + sectionName;
        drawText(footer, 54, 50, 0.90f, 0.93f, 0.98f);
        drawText(cardLabel, 825, 50, 0.45f, 0.82f, 1.0f);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}

