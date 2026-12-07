// Kerosene - entry point. Two script fibers: the UI fiber (input, menu, per-frame features, HUD) never
// waits; the worker fiber (jobs.cpp) runs anything that has to wait for the game. Only one copy of Kerosene runs a
// game (instance.cpp): any other copy's UI fiber waits in instance::waitForTurn and does nothing.
#include "kerosene.h"

HMODULE g_module = nullptr;
bool g_unloaded = false;

namespace {
void buildMenus() {
    const int home = ui::create("主菜单", "main_menu");  // id 0: where the menu opens
    const int playerM = player::buildMenu();
    const int spawner = vehicles::buildSpawner();
    const int vopts = vehicles::buildOptions();
    const int weaponsM = weapons::buildMenu();
    const int pedM = peds::buildMenu();
    const int wardrobeM = wardrobe::buildMenu();
    const int animsM = anims::buildMenu();
    const int npcM = npc::buildMenu();
    const int guardsM = bodyguards::buildMenu();
    const int creator = freecam::buildMenu();
    const int locs = locations::buildMenu();
    const int marks = bookmarks::buildMenu();
    const int worldM = world::buildWorld();
    const int visualsM = visuals::buildMenu();
    const int timeM = world::buildTime();
    const int mission = world::buildMission();
    const int settingsM = settingsm::buildMenu();

    ui::get(creator).link("已保存地点", marks, "Your named X, Y, Z bookmarks.");
    ui::get(pedM).link("衣柜（杰森和露西娅）", wardrobeM, "Every piece of clothing, hairstyle, tattoo and accessory in the game.");
    ui::get(pedM).link("动作", animsM, "Every scenario animation in the game, on you or the peds around you.");
    ui::get(home)
        .link("玩家", playerM, "无敌、隐身、穿墙飞行、第一人称、通缉等级、现金和角色状态。")
        .link("武器", weaponsM, "浏览武器名称和武器配置，设置无限弹药、爆炸弹和射击模式。")
        .link("生成载具", spawner, "按类别生成载具，可直接坐进车内或移除上一次生成的载具。")
        .link("载具设置", vopts, "速度表、修车、性能、载具无敌和车漆。")
        .link("衣柜", wardrobeM, "Jason's and Lucia's clothing, hair, tattoos and accessories: what they wear now, and every item in the game.")
        .link("动作", animsM, "Every scenario animation in the game (dance, smoke, sit, lean, phone, workout...), on you or nearby peds.")
        .link("行人", pedM, "Spawn any ped beside you, or become one. Story, police, gangs, animals and the rest.")
        .link("附近角色管理", npcM, "Director mode: scan, select, marker, and command nearby peds.")
        .link("保镖", guardsM, "Armed guards that follow you, ride with you and fight anyone who comes for you.")
        .link("创作与自由镜头", creator, "Ghost Observer, detached freecam, saved locations.")
        .link("地点", locs, "Teleport to 1,400+ named places: search, nearest, by region or category, interiors.")
        .link("传送与收藏", marks, "传送到导航点、指定坐标或收藏地点。")
        .link("世界", worldM, "冻结交通和行人，调整暴乱模式、区域清理和密度。")
        .link("显示辅助", visualsM, "ESP for peds and vehicles, waypoint marker, crosshair, radar, info panel, hide from capture.")
        .link("时间与天气", timeM, "调整游戏速度、时间和天气。")
        .link("任务", mission, "强制当前任务失败。")
        .link("菜单设置", settingsM, "调整菜单位置、配色和快捷键，设置录制模式并查看诊断。");
}

void uiMain() {
    // One UI per copy: a host that starts this script twice gets one menu, not two that both act on every key.
    static bool started = false;
    if (started) {
        util::log("UI script started a second time in this copy: the second one stops");
        return;
    }
    started = true;
    instance::waitForTurn();  // another copy of Kerosene may already run this game: then nothing below runs
    srand(GetTickCount());
    settingsm::load();
    speedometer::load();
    visuals::load();
    models::load();
    bookmarks::load();
    locations::load();
    buildMenus();

    // One log line for the start (the notification says the same, so it isn't logged a second time).
    const uint32_t ver = getGameVersion();
    const std::string key = ui::keyName(ui::hotkey(ui::Hotkey::Menu));
    util::log("v%s ready (game %u, ViceHook %06X, %s): %s opens the menu", KEROSENE_VERSION_STRING, ver, getHookVersion(),
              ui::layerName(), key.c_str());
    if (ver != KEROSENE_GAME_BUILD)
        util::toast("Kerosene v%s: untested game build %u (made for " KEROSENE_GAME_BUILD_STR ")", KEROSENE_VERSION_STRING, ver);
    else
        util::toast("Kerosene v%s ready: %s opens the menu (pad: RB + d-pad left)", KEROSENE_VERSION_STRING, key.c_str());

    bool recovered = false;
    double last = util::now();
    for (;;) {
        const double now = util::now();
        const float dt = float(std::min(0.1, std::max(0.0, now - last)));
        last = now;
        if (!instance::heartbeat(now)) {  // another copy took this game over: stand by until it's ours again
            instance::waitForTurn();
            last = util::now();
            continue;
        }
        if (!g_unloaded) {
            if (!recovered && game::me().valid()) {
                freecam::recoverAfterReload();
                noclip::recoverAfterReload();
                recovered = true;
            }
            ui::tick(now, dt);  // input first: features below read this frame's keys
            if (ui::keyPressed(ui::hotkey(ui::Hotkey::CleanMode)) && !ui::textInputActive() && !ui::capturingKey()) {
                ui::settings.cleanMode = !ui::settings.cleanMode;
                if (!ui::settings.cleanMode) util::notify("Clean recording mode off");
            }
            models::validateSome(40);
            game::learnRotationUnits();
            game::trackAim(now);
            player::tick(now);
            weapons::tick(now);
            vehicles::tick(now);
            speedometer::tick(now);
            visuals::tick(now);
            peds::tick();
            game::transformTick(now);
            npc::tick(now);
            bodyguards::tick(now);
            world::tick(now);
            noclip::tick(now, dt);
            freecam::tick(now, dt);
            firstperson::tick(now);
            selftest::tick(now);
            lab::tick(now);
            npc::drawHud();
            freecam::drawHud();
            noclip::drawHud();
            visuals::draw();
            speedometer::draw();
        }
        WAIT(0);
    }
}
}  // namespace

BOOL APIENTRY DllMain(HMODULE module, DWORD reason, LPVOID) {
    switch (reason) {
    case DLL_PROCESS_ATTACH:
        g_module = module;
        DisableThreadLibraryCalls(module);
        scriptRegister(module, uiMain);
        scriptRegister(module, jobs::workerMain);
        keyboardHandlerRegister(ui::onKeyboard);
        break;
    case DLL_PROCESS_DETACH:
        firstperson::shutdown();  // puts the game's camera call and view request back (no natives)
        keyboardHandlerUnregister(ui::onKeyboard);
        scriptUnregister(module);
        instance::release();      // a copy that waits can take the game over (no natives)
        break;
    }
    return TRUE;
}
