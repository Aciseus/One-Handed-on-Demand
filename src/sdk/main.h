// ViceHook SDK: the functions ViceHook.dll exports to plugins (.asi).
#pragma once
#include <windows.h>
#include "types.h"

#ifdef __cplusplus
#define VH_EXTERN extern "C"
#else
#define VH_EXTERN extern
#endif
#ifdef VICEHOOK_BUILDING
#define VH_API VH_EXTERN __declspec(dllexport)
#else
#define VH_API VH_EXTERN __declspec(dllimport)
#endif
#define VH_DEPRECATED(why) __declspec(deprecated(why))

// ---- Scripts --------------------------------------------------------------
VH_API void scriptRegister(HMODULE module, void (*main)());
VH_API void scriptUnregister(HMODULE module);
VH_API void scriptRegisterAdditionalThread(HMODULE module, void (*main)());
VH_API void scriptWait(DWORD ms);
#define WAIT(ms) scriptWait(ms)

// ---- Natives --------------------------------------------------------------
VH_API void nativeInit(uint64_t id);
VH_API void nativePush64(uint64_t cell);
VH_API uint64_t* nativeCall();
VH_API BOOL nativeExists(uint64_t id);

// ---- Keyboard & Pad -----------------------------------------------------
typedef void (*KeyboardHandler)(DWORD key, WORD repeats, BYTE scanCode, BOOL isExtended,
                                BOOL isWithAlt, BOOL wasDownBefore, BOOL isUpNow);
VH_API void keyboardHandlerRegister(KeyboardHandler handler);
VH_API void keyboardHandlerUnregister(KeyboardHandler handler);
#define VH_BLOCK_KEYBOARD 1
#define VH_BLOCK_PAD_NAV 2
#define VH_BLOCK_MOUSE 4
#define VH_BLOCK_MOUSE_POINTER 8
VH_API void blockGameInput(uint32_t what);
VH_API void blockGameKey(int vk);
VH_API int keyToText(DWORD vk, char* out, int cap);
typedef struct VhPad {
    WORD buttons;
    BYTE leftTrigger, rightTrigger;
    SHORT thumbLX, thumbLY, thumbRX, thumbRY;
} VhPad;
VH_STATIC_ASSERT(sizeof(VhPad) == 12, "VhPad keeps its size for good");
VH_API BOOL getPadState(VhPad* out);
#define VH_PAD_XBOX 1
#define VH_PAD_PLAYSTATION 2
#define VH_PAD_OTHER 3
VH_API int getPadKind();

typedef struct VhMouse {
    uint32_t size;
    float x, y;
    BOOL inside;
    uint32_t buttons;
    int32_t wheel;
} VhMouse;
VH_STATIC_ASSERT(sizeof(VhMouse) == 24, "VhMouse keeps its size for good");
VH_API BOOL getMouseState(VhMouse* out);

// ---- Overlay Drawing ------------------------------------------------------
VH_API void drawRect(float x, float y, float w, float h, uint32_t rgba);
VH_API void drawText(const char* utf8, float x, float y, float size, uint32_t rgba, int align);
VH_API float getTextWidth(const char* utf8, float size);
VH_API int createTexture(const char* utf8Path);
VH_API void drawImage(int texture, float x, float y, float w, float h, float opacity);
VH_API int createTextureFromPixels(const uint32_t* bgra, int width, int height);
VH_API BOOL setTexturePixels(int texture, const uint32_t* bgra, int width, int height);
VH_API void showNotification(const char* utf8);
VH_API void drawTextFont(const char* utf8, float x, float y, float size, uint32_t rgba, int align, int font);
VH_API void drawPoly(const float* xy, int n, uint32_t rgba);
VH_API void drawLine(float x1, float y1, float x2, float y2, float width, uint32_t rgba);
VH_API void beginMask(const uint8_t* alpha, int w, int h);
VH_API void endMask();
VH_API void drawImageAdd(int texture, float x, float y, float w, float h, uint32_t tint);
VH_API void preloadTextures(const int* ids, int n);
VH_API void releaseTexture(int texture);
VH_API int createFont(const char* utf8PathOrFamily, int weight, BOOL italic);
VH_API float getTextWidthFont(const char* utf8, float size, int font);
VH_API BOOL getImageInfo(int texture, int* width, int* height, int* frames, int* durationMs);
VH_API void drawImageFrame(int texture, int frame, float x, float y, float w, float h, float opacity);
VH_API void drawImagePart(int texture, float sx, float sy, float sw, float sh, float x, float y, float w, float h, float opacity);
typedef struct VhAtlasPlace { int x, y, w, h; float originX, originY, advance; } VhAtlasPlace;
VH_API int gameAtlas(int* texture, int* width, int* height, float* em);
VH_API int gameAtlasError(char* out, int cap);
VH_API BOOL gameAtlasFont(int index, char* name, int cap, float* ascent, float* descent);
VH_API BOOL gameAtlasGlyph(const char* font, uint32_t code, VhAtlasPlace* out);
VH_API BOOL gameAtlasIcon(const char* name, VhAtlasPlace* out);
VH_API BOOL gameAtlasIconName(int index, char* name, int cap);
VH_API int gameAtlasAt(const char* font, float em, int* texture, int* width, int* height);
VH_API int gameAtlasAtError(const char* font, float em, char* out, int cap);
VH_API BOOL gameAtlasAtGlyph(const char* atlasFont, float em, const char* font, uint32_t code, VhAtlasPlace* out);
VH_API BOOL gameAtlasAtIcon(float em, const char* name, VhAtlasPlace* out);
VH_API int gameAtlasSdf(const char* font, int* texture, int* width, int* height, float* em, float* spread);
VH_API int gameAtlasSdfError(const char* font, char* out, int cap);
VH_API BOOL gameAtlasSdfGlyph(const char* atlasFont, const char* font, uint32_t code, VhAtlasPlace* out);
VH_API void drawImagePartSdf(int texture, float sx, float sy, float sw, float sh, float x, float y, float w, float h, uint32_t rgba, float spread);
#define VH_TEXT_ONE_LINE 0
#define VH_TEXT_WRAP 1
#define VH_TEXT_SHRINK 2
typedef struct VhTextStyle {
    uint32_t size;
    int font;
    float textSize;
    uint32_t rgba, rgbaBottom;
    float outline;
    uint32_t outlineRgba;
    float shadowX, shadowY, shadowBlur;
    uint32_t shadowRgba;
    float tracking;
    int noKerning, align, fit;
    float lineSpacing;
} VhTextStyle;
VH_STATIC_ASSERT(sizeof(VhTextStyle) == 64, "VhTextStyle grows only at its end");
VH_API int textStyleCreate(const VhTextStyle* style);
VH_API void drawTextStyled(const char* utf8, float x, float y, float w, float h, int style);
VH_API void drawGameText(const char* font, const char* utf8, float x, float y, float w, float h, int style);
VH_API int layerBegin(int layer);
VH_API void layerEnd();
VH_API void layerDraw(int layer, float dx, float dy);
VH_API void layerFree(int layer);
VH_API void drawBlur(float x, float y, float w, float h, float strength, uint32_t tint);
VH_API void drawGradient(float x, float y, float w, float h, uint32_t from, uint32_t to, int across, float radius,
                         float line);
VH_API void clipBegin(float x, float y, float w, float h);
VH_API void clipEnd();
VH_API int catalogGet(const char* kind, char* out, int cap);
VH_API int catalogGetError(char* out, int cap);
#define VH_PART_RIM_SIZE 0x3D37E0DFu
#define VH_PART_WHEEL_SIZE 0x50A76E0Eu
#define VH_PART_WHEEL_WIDTH 0x96BEECA0u
VH_API int vehicleModFits(Vehicle vehicle, uint32_t part);
VH_API BOOL vehiclePartValue(uint32_t part, uint32_t field, float* out);
VH_API int thumbGet(const char* kind, const char* key, int size);
VH_API int thumbGetError(char* out, int cap);
#define VH_HANDLING_MASS 0x4BC594CBu
#define VH_HANDLING_TOP_SPEED 0xB52D7A76u
#define VH_HANDLING_SPEED_CAP 0x03F0E258u
#define VH_HANDLING_TURN_CAP 0xA53EB712u
#define VH_HANDLING_UPSHIFT 0x138D6563u
#define VH_HANDLING_GEAR_COUNT 0xF74439D3u
#define VH_HANDLING_GEAR_RATIO(n) (0x1A356EF1u + (uint32_t)(n))
#define VH_HANDLING_GRIP 0x6FAD1258u
#define VH_HANDLING_BRAKE_FORCE 0x16AA4AD2u
#define VH_HANDLING_TRACTION_BIAS 0x5AE5DD39u
#define VH_HANDLING_LOW_SPEED_TRACTION_LOSS 0x320358FFu
#define VH_HANDLING_STEERING_LOCK 0x4E509B0Du
#define VH_HANDLING_HANDBRAKE_FORCE 0x69876089u
#define VH_HANDLING_WHEEL_MASS 0x80EFA1C7u
VH_API BOOL vehicleHandlingSet(Vehicle vehicle, uint32_t field, float value);
VH_API BOOL vehicleHandlingGet(Vehicle vehicle, uint32_t field, float* out);
VH_API void vehicleHandlingReset(Vehicle vehicle);
VH_API BOOL vehicleSirenTraffic(Vehicle vehicle, BOOL on);
VH_API BOOL pedBoneRotationSet(Ped ped, int boneTag, float x, float y, float z);
VH_API void pedBoneRotationClear(Ped ped, int boneTag);
VH_API BOOL pedBoneTransformSet(Ped ped, int boneTag, float tx, float ty, float tz, float sx, float sy, float sz);
VH_API void pedBoneTransformClear(Ped ped, int boneTag);
VH_API int cameraViewMode();
VH_API BOOL cameraViewModeSet(int mode);
VH_API BOOL weaponStatGet(uint32_t weapon, const char* stat, float* value);
VH_API BOOL weaponStatSet(uint32_t weapon, const char* stat, float value);
VH_API BOOL weaponStatClear(uint32_t weapon, const char* stat);
typedef struct VhAmmo {
    uint32_t weapon;
    int32_t magazineSize;
    int32_t rounds;
    int32_t total;
} VhAmmo;
VH_API int pedAmmo(Ped ped, VhAmmo* out, int cap);
VH_API BOOL pedAmmoSet(Ped ped, uint32_t weapon, int rounds, int total);
#define VH_PEDAL_GAS 0
#define VH_PEDAL_BRAKE 1
VH_API BOOL vehiclePedal(Ped vehicle, int pedal, float value, int ms);
VH_API BOOL itemInfoAdd(uint32_t newKey, uint32_t cloneKey);
VH_API BOOL itemInfoRemove(uint32_t key);
VH_API BOOL itemInfoHas(uint32_t key);
VH_API BOOL awardAdd(uint32_t newKey, uint32_t item, uint32_t like);
VH_API BOOL awardRemove(uint32_t key);
VH_API BOOL awardHas(uint32_t key);
VH_API BOOL itemPriceAdd(uint32_t item, uint32_t like);
VH_API BOOL itemPriceRemove(uint32_t item);
VH_API BOOL itemPriceHas(uint32_t item);
typedef struct VhWheel {
    float radius;
    float rotationSpeed;
    float load;
    float driveShare;
    uint32_t driven;
} VhWheel;
VH_API int vehicleWheels(Ped vehicle, VhWheel* out, int cap);

// ---- Spawning -------------------------------------------------------------
VH_API BOOL spawnObject(uint64_t modelKey, Vector3 pos, Object* out);
VH_API BOOL spawnVehicle(uint64_t modelKey, Vector3 pos, float heading, Vehicle* out);
VH_API BOOL spawnPed(uint64_t modelKey, Vector3 pos, float heading, Ped* out);
#define VH_MARKER_WAYPOINT 0x85C4987Bu   // BLIP_STYLE_WAYPOINT: a green pin
#define VH_MARKER_FRIENDLY 0xFAAB68A9u   // BLIP_STYLE_FRIENDLY: a small blue dot
#define VH_MARKER_OBJECTIVE 0x1857A152u  // BLIP_STYLE_OBJECTIVE: a pink dot
#define VH_MARKER_SAFEHOUSE 0xFA79D23Fu  // BLIP_STYLE_SAFEHOUSE: the safehouse icon, named "Safehouse" on the map
#define VH_MARKER_COLOUR_RED 0x4A03AC42u        // 216, 48, 58
#define VH_MARKER_COLOUR_GREEN 0x0493C56Cu      // 73, 172, 89
#define VH_MARKER_COLOUR_LIGHT_BLUE 0xBAA4FFB4u // 93, 213, 240
#define VH_MARKER_COLOUR_YELLOW 0x020EAFA0u     // 255, 212, 100
#define VH_MARKER_COLOUR_GOLD 0x1AD05544u       // 250, 183, 8
#define VH_MARKER_COLOUR_ORANGE 0x5496DDC0u     // 171, 82, 21
#define VH_MARKER_COLOUR_PURPLE 0x3B249995u     // 170, 129, 222
#define VH_MARKER_COLOUR_PINK 0x550E9B04u       // 255, 116, 166
#define VH_MARKER_COLOUR_WHITE 0x3E772F40u      // 255, 255, 255
#define VH_MARKER_COLOUR_GREY 0x4BDC0561u       // 136, 136, 136
VH_API int mapMarkerAdd(Vector3 pos, uint32_t style);
VH_API int mapMarkerAddForEntity(Entity entity, uint32_t style);
VH_API BOOL mapMarkerMove(int id, Vector3 pos);
VH_API BOOL mapMarkerRemove(int id);
VH_API BOOL mapMarkerName(int id, uint32_t label);
typedef struct VhMarkerInfo {
    uint32_t style, sprite, category;  // category: the filter row's
    float scale;
} VhMarkerInfo;
VH_API BOOL mapMarkerSprite(int id, uint32_t sprite);
VH_API BOOL mapMarkerColour(int id, uint32_t colour);
VH_API BOOL mapMarkerScale(int id, float scale);
VH_API BOOL mapMarkerInfo(int id, VhMarkerInfo* out);
VH_API int pictureDictionaryLoad(const char* dictionary);
VH_API uint32_t mapSpriteAdd(const char* dictionary, const char* texture);
VH_API BOOL mapSpriteSwap(uint32_t sprite, const char* dictionary, const char* texture);
VH_API void mapSpriteRestore(uint32_t sprite);
VH_API BOOL uiPictureSwap(uint64_t key, const char* dictionary, const char* texture);
VH_API void uiPictureRestore(uint64_t key);
VH_API BOOL giveWeapon(Ped ped, uint32_t weaponKey);
VH_API BOOL giveItem(Ped ped, uint32_t itemKey, int count);
VH_API int itemCount(Ped ped, uint32_t itemKey);
VH_API int wardrobeItems(Ped ped, uint32_t* out, int cap);

VH_API uint32_t itemAwardGrant(uint32_t award);
VH_API BOOL shopItemAdd(uint32_t shop, uint32_t item, uint32_t category);
VH_API BOOL shopItemRemove(uint32_t shop, uint32_t item, uint32_t category);
VH_API int shopItems(uint32_t shop, uint32_t* out, int cap);
VH_API BOOL wheelItemAdd(uint32_t key);
VH_API BOOL wheelItemRemove(uint32_t key);
VH_API BOOL wheelItemHas(uint32_t key);
#define VH_STREAM_CLIP_DICTIONARY 67
typedef struct VhStreamFile {
    char name[256];
    uint32_t hash, type;
    uint64_t key;
    uint32_t index, flags;
} VhStreamFile;
VH_API int streamFiles(uint32_t type, VhStreamFile* out, int cap);
#define VH_WORLD_PEDS 0
#define VH_WORLD_VEHICLES 1
#define VH_WORLD_OBJECTS 2
#define VH_WORLD_PICKUPS 3
VH_API int worldGetAll(int kind, Entity* out, int cap);
VH_API BOOL poolCapacity(int kind, int* used, int* max);

typedef struct VhScriptSpawns {
    uint32_t thread;
    uint32_t script;
    int vehicles, peds, objects;
} VhScriptSpawns;
VH_API BOOL scriptSpawnCount(int kind, int* count, int* limit);
VH_API int scriptSpawnCounts(VhScriptSpawns* out, int cap);
VH_API uint32_t radioStationAdd(const char* id, const char* name, const wchar_t* folder);
VH_API BOOL radioStationRemove(uint32_t station);
VH_API BOOL radioStationIcon(uint32_t station, uint64_t icon);
VH_API BOOL radioStationTune(uint32_t station);
VH_API uint32_t radioStationNow();
VH_API BOOL vehiclePlateGet(Vehicle v, char* out, int cap);
VH_API BOOL vehiclePlateSet(Vehicle v, const char* text);
typedef struct VhUpdate {
    char name[64];
    char current[24];
    char latest[24];
    int newer;
    int answered;
    char file[128];
    char sha256[65];
    char url[200];
} VhUpdate;
VH_API int updatesState();
VH_API void updatesAnswer(BOOL yes);
VH_API BOOL updatesCheck();
VH_API int updatesStatus(int* requests);
VH_API int updatesList(VhUpdate* out, int cap);
VH_API BOOL spawnPedOutfit(uint64_t modelKey, Vector3 pos, float heading, uint32_t outfit, Ped* out);

// ---- The Game's HUD ---------------------------------------------------
VH_API BOOL hudObjective(const char* text, int ms);
VH_API BOOL hudObjectiveClear();
VH_API int hudObjectiveGet(char* out, int cap);
VH_API int hudHint(const char* title, const char* body, float seconds);
VH_API void hudHintClear(int id);
VH_API int hudMessageStatus(int id);
VH_API uint32_t hudSubtitle(const char* text, int ms);
VH_API BOOL hudSubtitleClear(uint32_t handle);
VH_API int hudSubtitleCount();
#define VH_NOTICE_TIP 4
#define VH_NOTICE_TOAST 11
VH_API int hudNotice(int kind, const char* text, float seconds);
VH_API void hudNoticeClear(int kind, int id);
VH_API int hudPrompt(const char* text);
VH_API int hudPromptFor(const char* text, uint32_t controlAction);
VH_API BOOL hudPromptPressed(int handle);
VH_API BOOL hudPromptShown(int handle);
VH_API void hudPromptDelete(int handle);
VH_API BOOL textLabelSet(uint32_t label, const char* text);
VH_API void textLabelClear(uint32_t label);
VH_API int textLabelGet(uint32_t label, char* out, int cap);

typedef void (*VhPauseRowFn)(int id, void* ctx);
typedef struct VhPauseRowInfo {
    int ready, inList, focused, opened, pageOpen;
} VhPauseRowInfo;
VH_API int pauseRowAdd(const char* label, const char* text, VhPauseRowFn fn, void* ctx);
VH_API BOOL pauseRowRemove(int id);
VH_API BOOL pauseRowInfo(int id, VhPauseRowInfo* out);
VH_API BOOL pauseRowPass(int id, BOOL pass);
VH_API int alertOpen(const char* heading, const char* body, const char* buttons);
VH_API BOOL alertUpdate(int id, const char* heading, const char* body, const char* buttons);
VH_API int alertPoll(int id);
VH_API int alertState(int id);
VH_API BOOL alertClose(int id);
VH_API int settingsSectionAdd(const char* label);
VH_API BOOL settingsSectionRemove(int id);

typedef void (*VhSettingsRowFn)(int id, void* ctx);
VH_API int settingsRowAdd(int section, const char* label, VhSettingsRowFn fn, void* ctx);
VH_API BOOL settingsRowRemove(int id);
VH_API int textureSwapAdd(const char* store, uint64_t offset, uint32_t storedSize, uint32_t size, const void* bytes);
VH_API BOOL textureSwapRemove(int id);
VH_API int textureReplace(const char* store, uint64_t key, const char* png);
VH_API int textureSwapReads(int id);
VH_API BOOL gameImageSet(void* base, uint64_t size);

// ---- Outfits, Time-Cycle & Money ---------------------------------------
VH_API uint32_t outfitSave(Ped ped);
VH_API BOOL outfitApply(Ped ped, uint32_t outfit);
VH_API void outfitRelease(uint32_t outfit);
VH_API int pedsDressed(Ped* out, int cap);
typedef struct VhWornPiece {
    uint32_t item;
    uint32_t category;
} VhWornPiece;
VH_API int pedWorn(Ped ped, VhWornPiece* out, int cap);
VH_API BOOL pedWornRemove(Ped ped, uint32_t item);
VH_API BOOL pedWornRemoveCategories(Ped ped, const uint32_t* categories, int count);

typedef struct VhWornKey {
    uint32_t item;
    uint32_t category;
    uint8_t key[12];
    uint32_t hasKey;
} VhWornKey;
VH_API int pedWornKeys(Ped ped, VhWornKey* out, int cap);

VH_API BOOL pedWornEquip(Ped ped, const uint8_t* key);
typedef struct VhBodyControl {
    uint32_t id;
    float value;
} VhBodyControl;
VH_API int pedBody(Ped ped, VhBodyControl* out, int cap);
VH_API BOOL pedBodySet(Ped ped, uint32_t id, float value);
VH_API BOOL timecycleSet(uint32_t modifier, float strength);
VH_API void timecycleClear();
VH_API BOOL timecycleVarGet(uint32_t var, float* value);
VH_API BOOL timecycleVarSet(uint32_t var, float value);
VH_API void timecycleVarClear(uint32_t var);
#define VH_MONEY_WALLET 0
#define VH_MONEY_STASH 1
#define VH_MONEY_CHECKING 2
#define VH_MONEY_SAVINGS 3
VH_API int64_t moneyGet(int which);
VH_API BOOL moneyAdd(int which, int64_t amount);

// ---- Vehicle Parts --------------------------------------------------------
VH_API int getVehicleParts(Vehicle vehicle, uint32_t* out, int cap);
VH_API BOOL addVehiclePart(Vehicle vehicle, uint32_t part);
VH_API BOOL removeVehiclePart(Vehicle vehicle, uint32_t part);
VH_API BOOL paintNearest(int slot, uint32_t rgb, uint32_t* part, uint32_t* colour, float* distance);
VH_API BOOL vehiclePaintNearest(Vehicle vehicle, int slot, uint32_t rgb, uint32_t* part, uint32_t* colour, float* distance);

// ---- Story ----------------------------------------------------------------
VH_API BOOL addStoryCash();
VH_API int flowRun(const char* line, char* out, int cap);
typedef struct VhFlow {
    BOOL running, ticking, busy;
    int activeNodes;
} VhFlow;
VH_STATIC_ASSERT(sizeof(VhFlow) == 16, "VhFlow keeps its size for good");
VH_API BOOL getFlowState(VhFlow* out);
VH_API BOOL setFlowRunning(BOOL run);
VH_API int getFlowActiveNodes(uint32_t* out, int cap);

// ---- Events ---------------------------------------------------------------
typedef void (*VhEventHandler)(const char* name, const char* json, void* ctx);
VH_API int eventSubscribe(HMODULE module, const char* name, VhEventHandler handler, void* ctx);
VH_API BOOL eventUnsubscribe(int id);
VH_API BOOL eventEmit(const char* name, const char* json);

// ---- Menu Pages -----------------------------------------------------------
#define VH_ITEM_ACTION 0
#define VH_ITEM_TOGGLE 1
#define VH_ITEM_CHOICE 2
#define VH_ITEM_SLIDER 3
#define VH_ITEM_LINK 4
#define VH_ITEM_INFO 5
typedef void (*VhMenuCallback)(int page, int item, int value, void* ctx);
typedef struct VhMenuItem {
    uint32_t size;
    int kind;
    const char* label;
    const char* options;
    int value, min, max, step;
    int link;
    VhMenuCallback callback;
    void* ctx;
} VhMenuItem;
VH_API int menuPageAdd(HMODULE module, const char* title);
VH_API int menuItemAdd(int page, const VhMenuItem* item);
VH_API BOOL menuItemSet(int page, int item, int value);
VH_API BOOL menuPageOpen(int page);
VH_API uint32_t menuRegistryVersion();
VH_API int menuPageList(int* ids, int cap);
VH_API int menuPageInfo(int page, char* title, int cap);
VH_API int menuItemInfo(int page, int item, VhMenuItem* out, char* label, int labelCap, char* options, int optionsCap);
VH_API BOOL menuItemUse(int page, int item, int value);
VH_API int menuTakeOpen();

// ---- Saves ----------------------------------------------------------------
VH_API uint32_t holdGameSaves(DWORD ms);
VH_API void dropHeldSaves(uint32_t bits);
VH_API int autosaveRunning();
typedef void (*NativeWatcher)(uint64_t id, const uint64_t* args, int argc, const uint64_t* ret);
VH_API BOOL nativeWatch(uint64_t id, NativeWatcher watcher);

// ---- Script Access -------------------------------------------------------
VH_API int scriptList(uint32_t* ids, uint32_t* hashes, int cap);
VH_API void* scriptStatics(uint32_t threadId, uint32_t module);
VH_API BOOL scriptFunctionCall(uint32_t program, uint32_t offset, const uint64_t* args, int argc, uint64_t* ret, int retc);
VH_API BOOL scriptNativeAs(uint32_t threadId, uint64_t native, const uint64_t* args, int argc, uint64_t* ret, int retc);

// ---- In-Game Phone ------------------------------------------------------
VH_API BOOL phoneAppAdd(uint32_t id, uint64_t icon);
VH_API BOOL phoneAppRemove(uint32_t id);
VH_API int phoneAppShown(uint32_t id);
VH_API int phoneHomeApps(uint32_t* out, int cap);
#define VH_PHONE_TILE_BADGE 1
VH_API int phoneHomeStatus(uint32_t* ids, uint32_t* flags, int cap);
VH_API int phoneHomeGeneration();
VH_API uint32_t phoneFocusedApp();
typedef struct VhPhoneThread {
    uint32_t thread;
    int messages;
    uint32_t newest;
    int unread;
} VhPhoneThread;
VH_API int phoneThreads(VhPhoneThread* out, int cap);
VH_API int phoneMessages(uint32_t thread, uint32_t* out, int cap);
VH_API int phoneMessageState(uint32_t message);
typedef struct VhPhoneContact {
    uint32_t contact;
    int simCount;
    uint32_t sims[4];
} VhPhoneContact;
typedef struct VhPhoneSim {
    uint32_t sim;
    uint32_t lead;
    uint32_t newest;
} VhPhoneSim;
VH_API int phoneContacts(VhPhoneContact* out, int cap);
VH_API int phoneSims(VhPhoneSim* out, int cap);
VH_API int phoneSimThreads(uint32_t sim, uint32_t* out, int cap);
VH_API BOOL phoneScreenShow(int layer);
VH_API BOOL phoneScreenOpen();

// ---- Sound ----------------------------------------------------------------
VH_API int audioPlay(const wchar_t* path, float volume, BOOL loop);
VH_API int audioPlayAt(const wchar_t* path, Vector3 pos, float range, float volume, BOOL loop);
VH_API int audioError(char* out, int cap);
VH_API BOOL audioStop(int id);
VH_API BOOL audioVolume(int id, float volume);
VH_API int audioPlaying(int id);
VH_API BOOL audioState(int id, uint64_t* samplesPlayed, float* volume);
VH_API BOOL audioMove(int id, Vector3 pos);

// ---- The Game's Frame ------------------------------------------------------
typedef struct VhPresent {
    uint32_t size;
    void* swapChain;
    void* queue;
    void* device;
    void* commandList;
    void* backBuffer;
    uint64_t rtv;
    int width, height;
    uint32_t format;
} VhPresent;
typedef void (*VhPresentFn)(const VhPresent* info, void* ctx);
VH_API int presentRegister(VhPresentFn fn, void* ctx);
VH_API BOOL presentUnregister(int id);
VH_API BOOL presentSeen();
VH_API int captureScreen(const char* utf8Path, BOOL overlay);
VH_API int captureScreenState(int id);

// ---- Misc -----------------------------------------------------------------
VH_API uint32_t getGameVersion();
VH_API int getGameBuildName(char* out, int cap);
VH_API bool gameStoryKnown();
VH_API int getHookFeature(const char* name);
VH_API uint32_t getHookVersion();
VH_API void logLine(const char* utf8);
VH_API void* getGameBase();
VH_API BOOL memRead(const void* address, void* out, size_t size);
VH_API BOOL memWrite(void* address, const void* in, size_t size);
VH_API int hookInstall(HMODULE module, void* target, void* detour, void** original, const void* expected, int expectedSize);
VH_API BOOL hookRemove(int id);
VH_API void* patternFind(const char* pattern, int* count);
VH_API void* getGameImage(size_t* size);
VH_API void* gameFn(const char* name);
VH_API int gameFieldInfo(const char* name, char* out, int cap);
VH_API BOOL gameFieldGet(Entity e, const char* name, double* value);
VH_API BOOL gameFieldSet(Entity e, const char* name, double value);
VH_API int inputClaim(HMODULE module, const char* owner, const int* keys, int count, const char* label);
VH_API void inputRelease(int id);
VH_API int inputConflicts(int id, char* out, int cap);
VH_API int inputClaimsText(char* out, int cap);
VH_API int inputOwnerPush(HMODULE module, const char* name, uint32_t block);
VH_API BOOL inputOwnerPop(int id);
VH_API BOOL inputOwnerIsTop(int id);
VH_API int inputOwnerTop(char* name, int cap);
VH_API BOOL entityOwnerSet(Entity entity, const char* owner);
VH_API int entityOwnerGet(Entity entity, char* out, int cap);
VH_API int entitiesOwnedBy(const char* owner, Entity* out, int cap);
VH_API int getNativeCount();
VH_API int getLayerName(char* out, int cap);
VH_API int getLogPath(char* out, int cap);
VH_API int getPatterns(char* out, int cap);
VH_API void pluginsReload();
VH_API void unloadHandlerRegister(HMODULE module, void (*handler)());
VH_API int getPluginCount();
VH_API float getPluginTime(int index, float* most);
#define VH_PLUGIN_SWITCHED_OFF 0x20564801u
#define VH_PLUGIN_NEEDS 0x20564802u
VH_API int getPluginNeeds(int index, char* out, int cap);
VH_API int getPluginInfo(int index, char* name, int cap, uint32_t* error);
VH_API int getHookBuild(char* out, int cap);
VH_API BOOL supportBundle(char* outPath, int cap);
#define VH_KEY_CONSOLE 0
#define VH_KEY_RELOAD 1
#define VH_KEY_COUNT 2
VH_API int getHookKey(int which);
VH_API BOOL setHookKey(int which, int vk);
VH_API void requestPluginReload();
VH_API void setPerfLog(BOOL on);
VH_API BOOL gameInView();
#define VH_RPFMOD_UNKNOWN -2
#define VH_RPFMOD_FAILED -1
#define VH_RPFMOD_QUEUED 0
#define VH_RPFMOD_RUNNING 1
#define VH_RPFMOD_DONE 2
VH_API int rpfModInstall(const char* utf8Path);
VH_API int rpfModUninstall(const char* utf8Name);
VH_API int rpfModList();
VH_API int rpfModJobState(int job);
VH_API int rpfModJobOutput(int job, char* out, int cap);
VH_API int rpfModInfo(char* out, int cap);

// ---- Exported By a Plugin -------------------------------------------------
// extern "C" __declspec(dllexport) void ViceHookOnLoad();
// Optional.