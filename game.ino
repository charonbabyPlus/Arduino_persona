#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "textures.h"

#define TFT_LED  7
#define TFT_RST  8
#define TFT_DC   9
#define TFT_CS   10
#define TFT_MOSI 11
#define TFT_SCK  12
#define TFT_MISO 13

Adafruit_ILI9341 tft(&SPI, TFT_DC, TFT_CS, TFT_RST);

const byte BTN_UP = 38, BTN_DOWN = 39, BTN_LEFT = 40, BTN_RIGHT = 41;
const byte BTN_A = 42, BTN_B = 21, BTN_START = 1, BTN_SELECT = 2;

const int SCREEN_W = 320;
const int SCREEN_H = 240;

const byte MAP_W = 16;
const byte MAP_H = 13;
const byte MAPS[2][MAP_H][MAP_W] = {
  {
    {1, 1, 3, 1, 1, 1, 3, 1, 1, 1, 3, 1, 1, 1, 3, 1},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 1, 1, 2, 1, 1, 1, 1, 2, 1, 1, 1, 1, 2, 1, 1},
    {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 4},
    {2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 2, 1, 1, 1, 1, 2, 1, 1, 1, 1, 2, 1, 1, 1},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  },
  {
    {1, 1, 3, 1, 1, 1, 3, 1, 1, 1, 3, 1, 1, 1, 3, 1},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1},
    {1, 1, 2, 1, 1, 1, 1, 2, 1, 1, 1, 1, 5, 1, 1, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {4, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 2, 1, 1, 1, 1, 1, 2, 1, 1, 1, 1, 1},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {3, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 3},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1},
    {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
  },
};
byte floorNum = 0;

float px = 2.5f, py = 5.5f;
float pa = 0.0f;
const float FOV = 60.0f * PI / 180.0f;
const float MOVE_SPEED = 2.6f;
const float ROT_SPEED  = 2.4f;

const byte EL_NONE = 0;
const byte EL_PHYS = 1;
const byte EL_FIRE = 2;
const byte EL_ICE  = 3;
const byte EL_ELEC = 4;
const byte EL_WIND = 5;
const byte EL_DARK = 6;

struct PersonaDef {
  const char* name;
  byte atk, hp, mp;
  const char* skill;
  byte cost, power;
  bool heal;
  byte elem;
};

const PersonaDef PERSONAS[] = {
  {"PIXIE",      1, 0, 8,  "DIA",     4, 10, true,  EL_NONE},
  {"JACK FROST", 2, 4, 4,  "BUFU",    4, 6,  false, EL_ICE},
  {"PYRO JACK",  3, 0, 6,  "AGI",     4, 7,  false, EL_FIRE},
  {"GOBLIN",     3, 6, 0,  "BASH",    3, 6,  false, EL_PHYS},
  {"VALKYRIE",   4, 6, 2,  "ZAN",     5, 8,  false, EL_WIND},
  {"ORCUS",      5, 10, 0, "MUDO",    5, 9,  false, EL_DARK},
  {"MOTHMAN",    4, 2, 8,  "ZIO",     5, 8,  false, EL_ELEC},
  {"CERBERUS",   6, 8, 2,  "AGILAO",  6, 11, false, EL_FIRE},
  {"LILIM",      5, 4, 10, "BUFLA",   6, 10, false, EL_ICE},
  {"GORGON",     7, 8, 4,  "ZIODYNE", 7, 12, false, EL_ELEC},
  {"ORPHEUS",    2, 4, 4,  "AGI",     3, 5,  false, EL_FIRE},
  {"IZANAGI",    5, 6, 4,  "ZIO",     5, 10, false, EL_ELEC},
};
const byte CHOICE_POOL = 10;

const int MAX_PERSONAS = 8;
byte myPersonas[MAX_PERSONAS] = {10};
byte personaCount = 1;
byte activePersona = 0;

int playerHp, playerMp;

int buffAtk = 0, buffHp = 0, buffMp = 0;

byte potionsHp = 0, potionsMp = 0;

struct Companion { bool active; byte persona; };
Companion companion = {false, 11};

int maxHp() { return 20 + PERSONAS[myPersonas[activePersona]].hp + buffHp; }
int maxMp() { return 10 + PERSONAS[myPersonas[activePersona]].mp + buffMp; }
int attackPower() { return PERSONAS[myPersonas[activePersona]].atk + buffAtk; }

void switchPersona() {
  activePersona = (activePersona + 1) % personaCount;
  if (playerHp > maxHp()) playerHp = maxHp();
  if (playerMp > maxMp()) playerMp = maxMp();
}

bool doorOpen[MAP_H][MAP_W];
bool showMap = false;

byte keys = 0;
const byte KEYS_NEED = 4;

byte mode = 0;
byte choiceA = 0, choiceB = 0;
bool pendingChoice = false;
bool winPending = false;

char msg[24] = "";
int msgMs = 0;

void showMsg(const char* s) {
  strncpy(msg, s, sizeof(msg) - 1);
  msg[sizeof(msg) - 1] = '\0';
  msgMs = 2000;
}

struct Enemy {
  float x, y;
  byte type;
  int hp;
  bool alive;
};

const int ENEMY_HP[]  = {12, 20, 24, 18, 60};
const int ENEMY_DMG[] = {3, 6, 7, 5, 12};

const byte ENEMY_WEAK[] = {EL_FIRE, EL_FIRE, EL_ICE, EL_DARK, EL_NONE};

const int MAX_FLOOR_SPAWNS = 9;
const float SPAWNS[2][MAX_FLOOR_SPAWNS][3] = {
  {
    {0, 6.5f, 5.5f},
    {0, 10.5f, 6.5f},
    {1, 2.5f, 2.0f},
    {2, 7.5f, 2.0f},
    {3, 12.5f, 2.0f},
    {3, 2.5f, 9.5f},
    {1, 7.5f, 9.5f},
    {2, 12.5f, 9.5f},
    {4, 13.5f, 5.5f},
  },
  {
    {0, 5.5f, 5.5f},
    {0, 10.5f, 6.5f},
    {1, 2.5f, 1.8f},
    {2, 7.5f, 1.8f},
    {3, 2.5f, 9.0f},
    {1, 10.5f, 9.0f},
    {4, 12.5f, 1.8f},
  },
};
const byte SPAWN_COUNT[2] = {9, 7};

const int MAX_ENEMIES = 16;
Enemy enemies[MAX_ENEMIES];
int enemyCount = 0;

const int MAX_BATTLE = 3;
int battleIds[MAX_BATTLE];
int battleCount = 0;

byte battleState = 0;
byte menuPos = 0;
byte itemPos = 0;
byte target = 0;
bool skillPending = false;
byte battler = 0;

char battleMsg[24] = "";
int battleTimer = 0;
byte nextAfterMsg = 0;
const byte NEXT_MENU = 0;
const byte NEXT_ENEMY = 1;
const byte NEXT_WIN = 2;
const byte NEXT_END = 3;
const byte NEXT_RUN = 4;

int battleCd = 0;

const char* MENU[] = {"ATTACK", "SKILL", "ITEM", "RUN"};

uint16_t fb[SCREEN_W * SCREEN_H];

float zbuf[SCREEN_W];

uint16_t shadePal[TEX_COUNT][8][256];

uint16_t ceilCol[SCREEN_H / 2];
uint16_t floorCol[SCREEN_H / 2];

const uint8_t FONT_ROWS = 5;
const uint8_t font3x5[][5] = {
  {7, 5, 5, 5, 7},
  {2, 6, 2, 2, 7},
  {7, 1, 7, 4, 7},
  {7, 1, 7, 1, 7},
  {5, 5, 7, 1, 1},
  {7, 4, 7, 1, 7},
  {7, 4, 7, 5, 7},
  {7, 1, 2, 2, 2},
  {7, 5, 7, 5, 7},
  {7, 5, 7, 1, 7},
  {2, 5, 7, 5, 5},
  {6, 5, 6, 5, 6},
  {3, 4, 4, 4, 3},
  {6, 5, 5, 5, 6},
  {7, 4, 6, 4, 7},
  {7, 4, 6, 4, 4},
  {3, 4, 5, 5, 3},
  {5, 5, 7, 5, 5},
  {7, 2, 2, 2, 7},
  {1, 1, 1, 5, 2},
  {5, 5, 6, 5, 5},
  {4, 4, 4, 4, 7},
  {5, 7, 7, 5, 5},
  {5, 7, 7, 7, 5},
  {7, 5, 5, 5, 7},
  {7, 5, 7, 4, 4},
  {7, 5, 5, 7, 3},
  {7, 5, 6, 5, 5},
  {7, 4, 7, 1, 7},
  {7, 2, 2, 2, 2},
  {5, 5, 5, 5, 7},
  {5, 5, 5, 5, 2},
  {5, 5, 7, 7, 5},
  {5, 5, 2, 5, 5},
  {5, 5, 2, 2, 2},
  {7, 1, 2, 4, 7},
  {0, 2, 0, 2, 0},
  {0, 2, 7, 2, 0},
  {1, 1, 2, 4, 4},
  {2, 2, 2, 0, 2},
  {4, 2, 1, 2, 4},
  {0, 0, 7, 0, 0},
};

const char* AVATAR_HERO[16] = {
  "....HHHHHHHH....",
  "..HHHHHHHHHHHH..",
  ".HHHHHHHHHHHHHH.",
  ".HHHHHSSSSHHHHH.",
  ".HHSSSSSSSSSSHH.",
  ".HHSEISSSSEISHH.",
  ".HHSIWSSSSIWSHH.",
  "..HSSSSSSSSSSH..",
  "..HSPPSSSSPPSH..",
  "..HSSSSMMSSSSH..",
  "...SSSSSSSSSS...",
  ".....SSSSSS.....",
  "...UUUUUUUUUU...",
  "..UUUUUUUUUUUU..",
  "..UUWWUUUUWWUU..",
  "..UUUUUUUUUUUU..",
};
const char* AVATAR_FRIEND[16] = {
  "....LLLLLLLL....",
  "..LLLLLLLLLLLL..",
  ".LLLLLLLLLLLLLL.",
  ".LLLLLSSSSLLLLL.",
  ".LLSSSSSSSSSSLL.",
  ".LLSEGSSSSGESLL.",
  ".LLSGWSSSSGWSLL.",
  ".LLSSSSSSSSSSLL.",
  ".LLSPPSSSSPPSLL.",
  ".LLSSSSMMSSSSLL.",
  ".LLSSSSSSSSSSLL.",
  ".LL..SSSSSS..LL.",
  ".LL.UUUUUUUU.LL.",
  ".LLUUUUUUUUUULL.",
  ".LLUWWUUUUWWULL.",
  "..LUUUUUUUUUUL..",
};

const char** AVATARS[] = {AVATAR_HERO, AVATAR_FRIEND};

uint16_t avatarColor(char c) {
  switch (c) {
    case 'H': return 0x2A8D;
    case 'L': return 0xFFB2;
    case 'S': return 0xFDB1;
    case 'E': return 0x2124;
    case 'I': return 0x3D1F;
    case 'G': return 0x05A0;
    case 'P': return 0xFCB4;
    case 'M': return 0x8800;
    case 'U': return 0x18F3;
    case 'W': return 0xFFFF;
  }
  return 0x0000;
}

void drawAvatar(int x, int y, int who) {
  const int scale = 3;

  for (int i = -2; i < 16 * scale + 2; i++) {
    fb[(y - 2) * SCREEN_W + x + i] = 0xFFFF;
    fb[(y - 1) * SCREEN_W + x + i] = 0xFFFF;
    fb[(y + 16 * scale) * SCREEN_W + x + i] = 0xFFFF;
    fb[(y + 16 * scale + 1) * SCREEN_W + x + i] = 0xFFFF;
    fb[(y + i) * SCREEN_W + x - 2] = 0xFFFF;
    fb[(y + i) * SCREEN_W + x - 1] = 0xFFFF;
    fb[(y + i) * SCREEN_W + x + 16 * scale] = 0xFFFF;
    fb[(y + i) * SCREEN_W + x + 16 * scale + 1] = 0xFFFF;
  }

  for (int row = 0; row < 16; row++) {
    for (int col = 0; col < 16; col++) {
      char c = AVATARS[who][row][col];
      if (c == '.') continue;
      uint16_t color = avatarColor(c);

      for (int dy = 0; dy < scale; dy++)
        for (int dx = 0; dx < scale; dx++)
          fb[(y + row * scale + dy) * SCREEN_W + x + col * scale + dx] = color;
    }
  }
}

byte cellAt(int x, int y) {
  if (x < 0 || y < 0 || x >= MAP_W || y >= MAP_H) return 1;
  byte v = MAPS[floorNum][y][x];
  if ((v == 2 || v == 5) && doorOpen[y][x]) return 0;
  return v;
}

bool justPressed(int pin) {
  static bool prev[64] = {false};
  bool now = (digitalRead(pin) == LOW);
  bool edge = now && !prev[pin];
  prev[pin] = now;
  return edge;
}

void loadFloor() {
  enemyCount = SPAWN_COUNT[floorNum];
  for (int i = 0; i < enemyCount; i++) {
    enemies[i].type = (byte)SPAWNS[floorNum][i][0];
    enemies[i].x = SPAWNS[floorNum][i][1];
    enemies[i].y = SPAWNS[floorNum][i][2];
    enemies[i].hp = ENEMY_HP[enemies[i].type];
    enemies[i].alive = true;
  }
  for (int y = 0; y < MAP_H; y++)
    for (int x = 0; x < MAP_W; x++) doorOpen[y][x] = false;
  keys = 0;
}

void goToFloor(byte f) {
  floorNum = f;
  loadFloor();
  battleCd = 2000;

  if (floorNum == 0) {
    px = 13.5f; py = 5.5f; pa = PI;
    showMsg("FLOOR 1");
  } else {
    px = 1.5f; py = 5.5f; pa = 0.0f;
    showMsg("FLOOR 2");
  }
}

void resetGame() {
  floorNum = 0;
  loadFloor();

  myPersonas[0] = 10;
  personaCount = 1;
  activePersona = 0;
  buffAtk = buffHp = buffMp = 0;
  potionsHp = potionsMp = 0;
  companion.active = false;

  px = 2.5f;
  py = 5.5f;
  pa = 0.0f;
  playerHp = maxHp();
  playerMp = maxMp();

  mode = 0;
  pendingChoice = false;
  winPending = false;
  battleCd = 0;
  msg[0] = '\0';
  msgMs = 0;
}

void setup() {
  pinMode(TFT_LED, OUTPUT);
  digitalWrite(TFT_LED, HIGH);

  int pins[] = {BTN_UP, BTN_DOWN, BTN_LEFT, BTN_RIGHT,
                BTN_A, BTN_B, BTN_START, BTN_SELECT};
  for (int i = 0; i < 8; i++) pinMode(pins[i], INPUT_PULLUP);

  SPI.begin(TFT_SCK, TFT_MISO, TFT_MOSI, TFT_CS);
  tft.begin(40000000);
  tft.setRotation(1);
  tft.fillScreen(ILI9341_BLACK);

  for (int t = 0; t < TEX_COUNT; t++) {
    for (int s = 0; s < 8; s++) {
      float k = 1.0f - s * 0.1f;
      for (int i = 0; i < 256; i++) {
        uint16_t c = TEX_PAL[t][i];
        int r = (c >> 11) & 0x1F;
        int g = (c >> 5) & 0x3F;
        int b = c & 0x1F;
        shadePal[t][s][i] = ((uint16_t)(r * k) << 11) |
                            ((uint16_t)(g * k) << 5) |
                             (uint16_t)(b * k);
      }
    }
  }

  for (int y = 0; y < SCREEN_H / 2; y++) {
    float t = y / (float)(SCREEN_H / 2 - 1);
    ceilCol[y]  = tft.color565(24 + 40 * t, 22 + 38 * t, 30 + 36 * t);
    floorCol[y] = tft.color565(86 - 52 * t, 66 - 38 * t, 48 - 26 * t);
  }

  resetGame();
}

void loop() {
  static uint32_t prevMs = millis();

  uint32_t now = millis();
  float dt = (now - prevMs) / 1000.0f;
  prevMs = now;
  if (dt > 0.1f) dt = 0.1f;

  if (msgMs > 0) msgMs -= (int)(dt * 1000);

  handleInput(dt);

  if (mode == 2 && battleState == 3) {
    battleTimer -= (int)(dt * 1000);
    if (battleTimer <= 0) doBattleNext();
  }

  renderFrame();
}

void handleInput(float dt) {

  if (mode == 3) {
    if (justPressed(BTN_A)) resetGame();
    return;
  }

  if (mode == 1) {
    if (justPressed(BTN_A)) takePersona(choiceA);
    else if (justPressed(BTN_B)) takePersona(choiceB);
    return;
  }

  if (mode == 2) {
    handleBattleInput();
    return;
  }

  float dirX = cosf(pa);
  float dirY = sinf(pa);

  if (digitalRead(BTN_LEFT)  == LOW) pa -= ROT_SPEED * dt;
  if (digitalRead(BTN_RIGHT) == LOW) pa += ROT_SPEED * dt;

  float step = 0;
  if (digitalRead(BTN_UP)   == LOW) step =  MOVE_SPEED * dt;
  if (digitalRead(BTN_DOWN) == LOW) step = -MOVE_SPEED * dt;

  if (step != 0) {
    const float R = 0.22f;
    float nx = px + dirX * step;
    float ny = py + dirY * step;

    if (cellAt((int)(nx + (dirX > 0 ? R : -R)), (int)py) == 0 &&
        !enemyNear(nx, py)) px = nx;
    if (cellAt((int)px, (int)(ny + (dirY > 0 ? R : -R))) == 0 &&
        !enemyNear(px, ny)) py = ny;
  }

  px = constrain(px, 0.3f, MAP_W - 0.3f);
  py = constrain(py, 0.3f, MAP_H - 0.3f);

  if (justPressed(BTN_A)) {
    int fx = (int)(px + dirX * 0.9f);
    int fy = (int)(py + dirY * 0.9f);

    if (fx >= 0 && fy >= 0 && fx < MAP_W && fy < MAP_H) {
      byte v = MAPS[floorNum][fy][fx];
      if (v == 2 && !doorOpen[fy][fx]) {
        doorOpen[fy][fx] = true;
      } else if (v == 4) {

        if (floorNum == 0) {
          if (keys >= KEYS_NEED) goToFloor(1);
          else showMsg("NEED 4 KEYS");
        } else {
          goToFloor(0);
        }
      } else if (v == 5 && !doorOpen[fy][fx]) {

        if (keys >= KEYS_NEED) doorOpen[fy][fx] = true;
        else showMsg("NEED 4 KEYS");
      }
    }
  }

  if (justPressed(BTN_B)) usePotion();

  if (justPressed(BTN_START)) switchPersona();

  if (justPressed(BTN_SELECT)) showMap = !showMap;

  if (battleCd > 0) {
    battleCd -= (int)(dt * 1000);
  } else {
    for (int i = 0; i < enemyCount; i++) {
      if (!enemies[i].alive) continue;
      float dx = enemies[i].x - px;
      float dy = enemies[i].y - py;
      float r = (enemies[i].type == 0 || enemies[i].type == 4) ? 1.3f : 0.9f;
      if (dx * dx + dy * dy < r * r) {
        startBattle(i);
        break;
      }
    }
  }
}

void usePotion() {
  if (playerHp < maxHp() && potionsHp > 0) {
    potionsHp--;
    playerHp = min(playerHp + 10, maxHp());
    showMsg("HP +10");
  } else if (playerMp < maxMp() && potionsMp > 0) {
    potionsMp--;
    playerMp = min(playerMp + 5, maxMp());
    showMsg("MP +5");
  } else {
    showMsg("NO ITEMS");
  }
}

void startBattle(int ei) {
  battleCount = 0;
  for (int j = 0; j < enemyCount && battleCount < MAX_BATTLE; j++) {
    if (!enemies[j].alive) continue;
    float dx = enemies[j].x - enemies[ei].x;
    float dy = enemies[j].y - enemies[ei].y;
    if (dx * dx + dy * dy < 1.5f * 1.5f) battleIds[battleCount++] = j;
  }
  menuPos = 0;
  battleState = 0;
  mode = 2;
}

void endBattle() {
  mode = 0;
  battleCd = 1500;
  if (winPending) {
    winPending = false;
    mode = 3;
  } else if (pendingChoice && personaCount < MAX_PERSONAS) {
    pendingChoice = false;
    choiceA = random(CHOICE_POOL);
    do {
      choiceB = random(CHOICE_POOL);
    } while (choiceB == choiceA);
    mode = 1;
  }
}

void setBattleMsg(const char* s, byte next) {
  strncpy(battleMsg, s, sizeof(battleMsg) - 1);
  battleMsg[sizeof(battleMsg) - 1] = '\0';
  nextAfterMsg = next;
  battleTimer = 900;
  battleState = 3;
}

int aliveBattleCount() {
  int n = 0;
  for (int i = 0; i < battleCount; i++)
    if (enemies[battleIds[i]].alive) n++;
  return n;
}

int firstAlive() {
  for (int i = 0; i < battleCount; i++)
    if (enemies[battleIds[i]].alive) return i;
  return 0;
}

int nextAlive(int from, int dir) {
  for (int k = 1; k <= battleCount; k++) {
    int i = (from + k * dir + battleCount * 2) % battleCount;
    if (enemies[battleIds[i]].alive) return i;
  }
  return from;
}

void playerAttack(int i) {
  Enemy& e = enemies[battleIds[i]];
  int dmg = attackPower();
  e.hp -= dmg;
  char b[24];
  snprintf(b, sizeof(b), "HIT %d", dmg);
  if (e.hp <= 0) {
    e.alive = false;
    onEnemyKilled(e.type);
  }

  setBattleMsg(b, aliveBattleCount() == 0 ? NEXT_WIN : NEXT_ENEMY);
}

void playerSkill(int i) {
  PersonaDef p = PERSONAS[myPersonas[activePersona]];
  playerMp -= p.cost;
  char b[24];
  if (p.heal) {
    playerHp = min(playerHp + p.power, maxHp());
    snprintf(b, sizeof(b), "%s +%d", p.skill, p.power);
  } else {
    Enemy& e = enemies[battleIds[i]];

    bool weak = (p.elem != EL_NONE && p.elem == ENEMY_WEAK[e.type]);
    int dmg = weak ? p.power * 2 : p.power;
    e.hp -= dmg;
    snprintf(b, sizeof(b), "%s%s %d", weak ? "WEAK " : "", p.skill, dmg);
    if (e.hp <= 0) {
      e.alive = false;
      onEnemyKilled(e.type);
    }
  }
  setBattleMsg(b, aliveBattleCount() == 0 ? NEXT_WIN : NEXT_ENEMY);
}

void useBattleItem() {
  if (itemPos == 0 && potionsHp > 0) {
    potionsHp--;
    playerHp = min(playerHp + 10, maxHp());
    setBattleMsg("HP +10", NEXT_ENEMY);
  } else if (itemPos == 1 && potionsMp > 0) {
    potionsMp--;
    playerMp = min(playerMp + 5, maxMp());
    setBattleMsg("MP +5", NEXT_ENEMY);
  } else {
    setBattleMsg("EMPTY", NEXT_MENU);
  }
}

void tryRun() {
  bool boss = false;
  for (int i = 0; i < battleCount; i++)
    if (enemies[battleIds[i]].type == 4) boss = true;
  if (!boss && random(100) < 70) {
    setBattleMsg("ESCAPED", NEXT_RUN);
  } else {
    setBattleMsg("NO ESCAPE", NEXT_ENEMY);
  }
}

void doEnemyTurn() {
  int total = 0;
  for (int i = 0; i < battleCount; i++) {
    if (enemies[battleIds[i]].alive)
      total += ENEMY_DMG[enemies[battleIds[i]].type];
  }
  playerHp -= total;
  if (playerHp <= 0) {
    mode = 0;
    playerDied();
    return;
  }
  char b[24];
  snprintf(b, sizeof(b), "ENEMY ATK -%d", total);
  setBattleMsg(b, NEXT_MENU);
}

void doBattleNext() {
  if (nextAfterMsg == NEXT_MENU) {
    battleState = 0;
  } else if (nextAfterMsg == NEXT_ENEMY) {
    doEnemyTurn();
  } else if (nextAfterMsg == NEXT_WIN) {
    setBattleMsg("WIN!", NEXT_END);
  } else if (nextAfterMsg == NEXT_END) {
    endBattle();
  } else if (nextAfterMsg == NEXT_RUN) {
    mode = 0;
    battleCd = 3000;
  }
}

void handleBattleInput() {
  if (battleState == 3) return;

  if (battleState == 0) {
    if (justPressed(BTN_UP))   menuPos = (menuPos + 3) % 4;
    if (justPressed(BTN_DOWN)) menuPos = (menuPos + 1) % 4;

    if (justPressed(BTN_START)) switchPersona();
    if (justPressed(BTN_A)) {
      if (menuPos == 0) {
        if (aliveBattleCount() > 1) {
          battleState = 1;
          target = firstAlive();
          skillPending = false;
        } else {
          playerAttack(firstAlive());
        }
      } else if (menuPos == 1) {
        PersonaDef p = PERSONAS[myPersonas[activePersona]];
        if (playerMp < p.cost) {
          setBattleMsg("NO MP", NEXT_MENU);
        } else if (p.heal) {
          playerSkill(0);
        } else if (aliveBattleCount() > 1) {
          battleState = 1;
          target = firstAlive();
          skillPending = true;
        } else {
          playerSkill(firstAlive());
        }
      } else if (menuPos == 2) {
        battleState = 2;
        itemPos = 0;
      } else {
        tryRun();
      }
    }
  } else if (battleState == 1) {
    if (justPressed(BTN_LEFT))  target = nextAlive(target, -1);
    if (justPressed(BTN_RIGHT)) target = nextAlive(target, +1);
    if (justPressed(BTN_B)) battleState = 0;
    if (justPressed(BTN_A)) {
      if (skillPending) {
        skillPending = false;
        playerSkill(target);
      } else {
        playerAttack(target);
      }
    }
  } else if (battleState == 2) {
    if (justPressed(BTN_UP))   itemPos = 0;
    if (justPressed(BTN_DOWN)) itemPos = 1;
    if (justPressed(BTN_B)) battleState = 0;
    if (justPressed(BTN_A)) useBattleItem();
  }
}

void onEnemyKilled(byte type) {
  if (type == 0) {

    if (random(2) == 0) potionsHp++;
    else potionsMp++;
    pendingChoice = true;
  } else if (type <= 3) {

    keys++;
    int b = random(3);
    if (b == 0) buffAtk++;
    else if (b == 1) { buffHp += 5; playerHp += 5; }
    else { buffMp += 3; playerMp += 3; }
  } else {

    if (floorNum == 0) {
      companion.active = true;
    } else {
      winPending = true;
    }
  }
}

void takePersona(byte idx) {
  myPersonas[personaCount] = idx;
  personaCount++;
  showMsg(PERSONAS[idx].name);
  mode = 0;
}

void playerDied() {
  resetGame();
  showMsg("YOU DIED");
}

bool enemyNear(float x, float y) {
  for (int i = 0; i < enemyCount; i++) {
    if (!enemies[i].alive) continue;
    float dx = enemies[i].x - x;
    float dy = enemies[i].y - y;
    float r = (enemies[i].type == 0 || enemies[i].type == 4) ? 1.2f : 0.35f;
    if (dx * dx + dy * dy < r * r) return true;
  }
  return false;
}

void renderFrame() {
  if (mode == 2) {
    renderBattle();
    return;
  }
  renderWalls();
  renderSprites();

  if (showMap) drawMinimap();

  drawHud();

  tft.drawRGBBitmap(0, 0, fb, SCREEN_W, SCREEN_H);
}

void renderWalls() {
  float dirX = cosf(pa);
  float dirY = sinf(pa);

  float t = tanf(FOV / 2);
  float planeX = -dirY * t;
  float planeY = dirX * t;

  for (int x = 0; x < SCREEN_W; x++) {

    float camX = 2.0f * x / SCREEN_W - 1.0f;
    float rdx = dirX + planeX * camX;
    float rdy = dirY + planeY * camX;

    int mapX = (int)px;
    int mapY = (int)py;
    float ddx = fabsf(1.0f / rdx);
    float ddy = fabsf(1.0f / rdy);
    int stepX, stepY;
    float sdx, sdy;
    if (rdx < 0) { stepX = -1; sdx = (px - mapX) * ddx; }
    else         { stepX =  1; sdx = (mapX + 1.0f - px) * ddx; }
    if (rdy < 0) { stepY = -1; sdy = (py - mapY) * ddy; }
    else         { stepY =  1; sdy = (mapY + 1.0f - py) * ddy; }

    int side = 0;
    byte cell = 0;

    for (int guard = 0; guard < 64; guard++) {
      if (sdx < sdy) { sdx += ddx; mapX += stepX; side = 0; }
      else           { sdy += ddy; mapY += stepY; side = 1; }
      cell = cellAt(mapX, mapY);
      if (cell != 0) break;
    }

    float perp = side == 0 ? sdx - ddx : sdy - ddy;
    if (perp < 0.05f) perp = 0.05f;
    zbuf[x] = perp;

    int lineH = (int)(SCREEN_H / perp);
    int y0 = SCREEN_H / 2 - lineH / 2;
    int yStart = max(0, y0);
    int yEnd = min(SCREEN_H - 1, y0 + lineH - 1);

    float wallX = side == 0 ? py + perp * rdy : px + perp * rdx;
    wallX -= floorf(wallX);
    int texX = (int)(wallX * TEX_SIZE);

    if (side == 0 && rdx > 0) texX = TEX_SIZE - 1 - texX;
    if (side == 1 && rdy < 0) texX = TEX_SIZE - 1 - texX;

    int shade = (int)(perp * 0.9f) + (side == 1 ? 2 : 0);
    if (shade > 7) shade = 7;

    const uint8_t*  tex = TEX_DATA[cell - 1] + texX;
    const uint16_t* pal = shadePal[cell - 1][shade];

    for (int y = 0; y < yStart; y++)
      fb[y * SCREEN_W + x] = ceilCol[y];

    float texStep = (float)TEX_SIZE / lineH;
    float texPos = (yStart - y0) * texStep;
    for (int y = yStart; y <= yEnd; y++) {
      int texY = (int)texPos & (TEX_SIZE - 1);
      fb[y * SCREEN_W + x] = pal[tex[texY * TEX_SIZE]];
      texPos += texStep;
    }

    for (int y = yEnd + 1; y < SCREEN_H; y++)
      fb[y * SCREEN_W + x] = floorCol[y - SCREEN_H / 2];
  }
}

void renderSprites() {
  float dirX = cosf(pa), dirY = sinf(pa);
  float t = tanf(FOV / 2);
  float planeX = -dirY * t, planeY = dirX * t;
  float invDet = 1.0f / (planeX * dirY - dirX * planeY);

  int order[MAX_ENEMIES];
  float dist[MAX_ENEMIES];
  for (int i = 0; i < enemyCount; i++) {
    order[i] = i;
    float dx = enemies[i].x - px, dy = enemies[i].y - py;
    dist[i] = dx * dx + dy * dy;
  }
  for (int i = 0; i < enemyCount; i++) {
    for (int j = i + 1; j < enemyCount; j++) {
      if (dist[order[j]] > dist[order[i]]) {
        int tmp = order[i]; order[i] = order[j]; order[j] = tmp;
      }
    }
  }

  for (int n = 0; n < enemyCount; n++) {
    int ei = order[n];
    if (!enemies[ei].alive) continue;

    float relX = enemies[ei].x - px;
    float relY = enemies[ei].y - py;
    float side = invDet * (dirY * relX - dirX * relY);
    float depth = invDet * (-planeY * relX + planeX * relY);
    if (depth < 0.2f) continue;

    int screenX = (int)(SCREEN_W / 2 * (1 + side / depth));
    int size = (int)(SCREEN_H / depth);
    int x0 = screenX - size / 2;
    int y0 = SCREEN_H / 2 - size / 2;

    int shade = (int)(depth * 0.9f);
    if (shade > 7) shade = 7;
    const uint8_t* data = TEX_DATA[5 + enemies[ei].type];
    const uint16_t* pal = shadePal[5 + enemies[ei].type][shade];

    int sxEnd = min(SCREEN_W - 1, x0 + size - 1);
    int syEnd = min(SCREEN_H - 1, y0 + size - 1);
    for (int sx = max(0, x0); sx <= sxEnd; sx++) {
      if (depth >= zbuf[sx]) continue;
      int texX = (sx - x0) * TEX_SIZE / size;
      for (int sy = max(0, y0); sy <= syEnd; sy++) {
        int texY = (sy - y0) * TEX_SIZE / size;
        byte c = data[texY * TEX_SIZE + texX];
        if (c == 0) continue;
        fb[sy * SCREEN_W + sx] = pal[c];
      }
    }
  }
}

void darken() {
  for (int i = 0; i < SCREEN_W * SCREEN_H; i++)
    fb[i] = (fb[i] >> 1) & 0x7BEF;
}

void renderBattle() {
  renderWalls();
  darken();

  drawBattleEnemies();
  drawBattleUi();

  tft.drawRGBBitmap(0, 0, fb, SCREEN_W, SCREEN_H);
}

void drawBattleEnemies() {
  int size = battleCount == 1 ? 120 : 90;
  for (int i = 0; i < battleCount; i++) {
    Enemy& e = enemies[battleIds[i]];
    if (!e.alive) continue;
    int cx = SCREEN_W / 2 + (int)((i - (battleCount - 1) / 2.0f) * 100);
    int cy = 95;

    const uint8_t* data = TEX_DATA[5 + e.type];
    const uint16_t* pal = shadePal[5 + e.type][0];
    for (int sx = cx - size / 2; sx < cx + size / 2; sx++) {
      if (sx < 0 || sx >= SCREEN_W) continue;
      int texX = (sx - (cx - size / 2)) * TEX_SIZE / size;
      for (int sy = cy - size / 2; sy < cy + size / 2; sy++) {
        if (sy < 0 || sy >= SCREEN_H) continue;
        int texY = (sy - (cy - size / 2)) * TEX_SIZE / size;
        byte c = data[texY * TEX_SIZE + texX];
        if (c == 0) continue;
        fb[sy * SCREEN_W + sx] = pal[c];
      }
    }

    char hp[10];
    snprintf(hp, sizeof(hp), "HP %d", e.hp);
    drawText(cx - strlen(hp) * 4, cy + size / 2 + 6, hp, 0xF800);

    if (battleState == 1 && i == target) {
      int ay = cy - size / 2 - 12;
      for (int row = 0; row < 8; row++)
        for (int dx = -(8 - row) / 2; dx <= (8 - row) / 2; dx++)
          fb[(ay + row) * SCREEN_W + cx + dx] = 0xF800;
    }
  }
}

void drawBattleUi() {

  for (int y = 170; y < SCREEN_H; y++)
    for (int x = 0; x < SCREEN_W; x++)
      fb[y * SCREEN_W + x] = 0x0000;
  for (int x = 0; x < SCREEN_W; x++) {
    fb[170 * SCREEN_W + x] = 0xFFFF;
    fb[171 * SCREEN_W + x] = 0xFFFF;
  }

  char line[24];

  drawAvatar(10, 180, battler);

  snprintf(line, sizeof(line), "HP %d/%d", playerHp, maxHp());
  drawText(70, 182, line, 0xF800);
  snprintf(line, sizeof(line), "MP %d/%d", playerMp, maxMp());
  drawText(70, 198, line, 0x07FF);
  drawText(70, 214, PERSONAS[myPersonas[activePersona]].name, 0xFFE0);

  if (battleState == 3) {
    drawTextCenter(196, battleMsg, 0xFFE0);
    return;
  }

  if (battleState == 0) {
    for (int i = 0; i < 4; i++) {
      snprintf(line, sizeof(line), "%s%s", i == menuPos ? ">" : " ", MENU[i]);
      drawText(220, 178 + i * 15, line, i == menuPos ? 0xFFE0 : 0xFFFF);
    }

    snprintf(line, sizeof(line), "%dMP", PERSONAS[myPersonas[activePersona]].cost);
    drawText(284, 178 + 15, line, 0x07FF);
  } else if (battleState == 1) {
    drawText(200, 196, "TARGET?", 0xFFE0);
  } else if (battleState == 2) {
    snprintf(line, sizeof(line), "%sHP POTION x%d",
             itemPos == 0 ? ">" : " ", potionsHp);
    drawText(170, 186, line, itemPos == 0 ? 0xFFE0 : 0xFFFF);
    snprintf(line, sizeof(line), "%sMP POTION x%d",
             itemPos == 1 ? ">" : " ", potionsMp);
    drawText(170, 202, line, itemPos == 1 ? 0xFFE0 : 0xFFFF);
  }
}

void drawMinimap() {
  const int S = 4;
  const int OX = 6, OY = 56;
  for (int y = 0; y < MAP_H; y++) {
    for (int x = 0; x < MAP_W; x++) {
      uint16_t c;
      switch (MAPS[floorNum][y][x]) {
        case 1:  c = 0xC618; break;
        case 2:  c = 0xFD20; break;
        case 3:  c = 0x067F; break;
        case 4:  c = 0x07E0; break;
        case 5:  c = 0xF800; break;
        default: c = 0x0000;
      }
      if ((MAPS[floorNum][y][x] == 2 || MAPS[floorNum][y][x] == 5) &&
          doorOpen[y][x])
        c = 0x4208;
      for (int dy = 0; dy < S; dy++)
        for (int dx = 0; dx < S; dx++)
          fb[(OY + y * S + dy) * SCREEN_W + OX + x * S + dx] = c;
    }
  }

  int cx = OX + (int)(px * S);
  int cy = OY + (int)(py * S);
  for (int i = 0; i < 6; i++) {
    int lx = cx + (int)(cosf(pa) * i);
    int ly = cy + (int)(sinf(pa) * i);
    fb[ly * SCREEN_W + lx] = 0xFFE0;
  }
  fb[cy * SCREEN_W + cx] = 0xF800;
}

void drawHud() {
  char line[24];

  snprintf(line, sizeof(line), "HP %d/%d", playerHp, maxHp());
  drawText(4, 4, line, 0xF800);
  snprintf(line, sizeof(line), "MP %d/%d", playerMp, maxMp());
  drawText(4, 16, line, 0x07FF);

  drawText(4, 28, PERSONAS[myPersonas[activePersona]].name, 0xFFE0);

  snprintf(line, sizeof(line), "POT %d/%d KEY %d/%d",
           potionsHp, potionsMp, keys, KEYS_NEED);
  drawText(4, 40, line, 0xFFFF);

  snprintf(line, sizeof(line), "F%d", floorNum + 1);
  drawText(SCREEN_W - strlen(line) * 8 - 4, 4, line, 0xFFFF);

  if (msgMs > 0) drawTextCenter(210, msg, 0xFFFF);

  if (mode == 1) {
    darken();
    drawTextCenter(80, "NEW PERSONA!", 0xFFE0);
    snprintf(line, sizeof(line), "A %s", PERSONAS[choiceA].name);
    drawTextCenter(110, line, 0xFFFF);
    snprintf(line, sizeof(line), "B %s", PERSONAS[choiceB].name);
    drawTextCenter(130, line, 0xFFFF);
  }

  if (mode == 3) {
    darken();
    drawTextCenter(70, "YOU WIN!", 0xFFE0);
    drawTextCenter(100, "THE SCHOOL IS FREE", 0xFFFF);
    drawTextCenter(130, "PRESS A TO RESTART", 0xFFFF);
  }
}

void drawText(int tx, int ty, const char* s, uint16_t color) {
  const int scale = 2;
  for (int i = 0; s[i] != '\0'; i++) {
    char c = s[i];
    if (c == ' ') continue;

    int glyph = -1;
    if (c >= '0' && c <= '9') glyph = c - '0';
    else if (c >= 'A' && c <= 'Z') glyph = c - 'A' + 10;
    else if (c == ':') glyph = 36;
    else if (c == '+') glyph = 37;
    else if (c == '/') glyph = 38;
    else if (c == '!') glyph = 39;
    else if (c == '>') glyph = 40;
    else if (c == '-') glyph = 41;
    if (glyph < 0) continue;

    for (int row = 0; row < FONT_ROWS; row++) {
      for (int col = 0; col < 3; col++) {
        if ((font3x5[glyph][row] >> (2 - col)) & 1) {

          for (int dy = 0; dy < scale; dy++)
            for (int dx = 0; dx < scale; dx++)
              fb[(ty + row * scale + dy) * SCREEN_W +
                 tx + i * 4 * scale + col * scale + dx] = color;
        }
      }
    }
  }
}

void drawTextCenter(int ty, const char* s, uint16_t color) {
  drawText((SCREEN_W - strlen(s) * 8) / 2, ty, s, color);
}
