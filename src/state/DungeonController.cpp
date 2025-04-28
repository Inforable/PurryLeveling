// src/state/DungeonController.cpp
#include "state/DungeonController.hpp"
#include "character/Fighter.hpp"
#include "mob/Mob.hpp"
#include "assets/Assets.hpp"
#include "util/DialogueManager.hpp"

#include <cstdlib>
#include <ctime>
#include <iostream>
#include <stdexcept>

DungeonController::DungeonController(sf::RenderWindow &window,
                                     char startRank,
                                     const std::string &tmxFile)
    : window_(window),
      dungeon_(startRank),
      hud_(HUD::Mode::Dungeon)
{
    std::srand(unsigned(std::time(nullptr)));

    //
    // 1) Load & bake the 21×15 template room
    //
    if (!map_.load(tmxFile))
        throw std::runtime_error("Failed to load template: " + tmxFile);
    auto const &tileset = map_.getTilesets().front();

    if (!floorTex_.loadFromFile(tileset.getImagePath()))
        throw std::runtime_error("Failed to load tileset image");
    floorTex_.setSmooth(false);

    firstGID_ = tileset.getFirstGID();
    auto tsz = map_.getTileSize();
    tileSize_ = {float(tsz.x), float(tsz.y)};

    // bake only the first tile‐layer into a VA
    for (auto &layerPtr : map_.getLayers())
    {
        if (layerPtr->getType() != tmx::Layer::Type::Tile)
            continue;
        auto const &TL = layerPtr->getLayerAs<tmx::TileLayer>();
        auto dims = TL.getSize();
        templateCols_ = dims.x;
        templateRows_ = dims.y;
        auto const &tiles = TL.getTiles();

        sf::VertexArray va(sf::Quads, dims.x * dims.y * 4);
        unsigned cols = floorTex_.getSize().x / tsz.x;

        for (unsigned y = 0; y < dims.y; ++y)
        {
            for (unsigned x = 0; x < dims.x; ++x)
            {
                unsigned i = x + y * dims.x;
                unsigned gid = tiles[i].ID;
                if (!gid)
                    continue;

                unsigned local = gid - firstGID_;
                float tx = (local % cols) * tileSize_.x;
                float ty = (local / cols) * tileSize_.y;
                int v = int(i) * 4;

                va[v + 0].position = {x * tileSize_.x, y * tileSize_.y};
                va[v + 1].position = {(x + 1) * tileSize_.x, y * tileSize_.y};
                va[v + 2].position = {(x + 1) * tileSize_.x, (y + 1) * tileSize_.y};
                va[v + 3].position = {x * tileSize_.x, (y + 1) * tileSize_.y};

                va[v + 0].texCoords = {tx, ty};
                va[v + 1].texCoords = {tx + tileSize_.x, ty};
                va[v + 2].texCoords = {tx + tileSize_.x, ty + tileSize_.y};
                va[v + 3].texCoords = {tx, ty + tileSize_.y};
            }
        }

        floorLayers_.push_back(std::move(va));
        break;
    }

    //
    // 2) Compute map→window scale & allocate RT
    //
    auto winSz = window_.getSize();
    float mapPxW = float(templateCols_) * tileSize_.x;
    float mapPxH = float(templateRows_) * tileSize_.y;
    mapScaleX_ = float(winSz.x) / mapPxW;
    mapScaleY_ = float(winSz.y) / mapPxH;
    sceneRT_.create(unsigned(mapPxW), unsigned(mapPxH));

    //
    // 3) Load TEXTURES
    //
    if (!chestTex_.loadFromFile(Assets::getChestPath()))
        throw runtime_error("Missing " + Assets::getChestPath());
    chestTex_.setSmooth(false);
    chestSpr_.setTexture(chestTex_);
    chestSpr_.setOrigin(chestTex_.getSize().x / 2.f,
                        chestTex_.getSize().y / 2.f);

    // load open‐chest
    if (!chestOpenTex_.loadFromFile(Assets::getChestOpenPath()))
        throw runtime_error("Missing " + Assets::getChestOpenPath());
    chestOpenTex_.setSmooth(false);
    chestOpenSpr_.setTexture(chestOpenTex_);
    chestOpenSpr_.setOrigin(chestOpenTex_.getSize().x / 2.f,
                            chestOpenTex_.getSize().y / 2.f);

    if (!regenTex_.loadFromFile(Assets::getRegenPath()))
        throw std::runtime_error("Missing " + Assets::getRegenPath());
    regenTex_.setSmooth(false);
    regenSpr_.setTexture(regenTex_);
    regenSpr_.setOrigin(regenTex_.getSize().x / 2.f, regenTex_.getSize().y / 2.f);

    // load horizontal door
    if (!horizontalDoorTex_.loadFromFile("assets/images/objects/horizontal_door.png"))
        throw std::runtime_error("Missing horizontal_door.png");
    horizontalDoorTex_.setSmooth(false);
    horizontalDoorSpr_.setTexture(horizontalDoorTex_);
    horizontalDoorSpr_.setOrigin(
        horizontalDoorTex_.getSize().x / 2.f,
        horizontalDoorTex_.getSize().y / 2.f);

    // load vertical door
    if (!verticalDoorTex_.loadFromFile("assets/images/objects/vertical_door.png"))
        throw std::runtime_error("Missing vertical_door.png");
    verticalDoorTex_.setSmooth(false);
    verticalDoorSpr_.setTexture(verticalDoorTex_);
    verticalDoorSpr_.setOrigin(
        verticalDoorTex_.getSize().x / 2.f,
        verticalDoorTex_.getSize().y / 2.f);

    //
    // 3b) Load decoration textures
    //
    // constexpr unsigned TORCH_FRAMES = 4;
    // constexpr float TORCH_FPS = 4.f;
    // constexpr float TORCH_SCALE = 1.0f;
    // auto torchFolder = Assets::getTorchPath(); // e.g. "assets/images/objects/torch"

    // // positions in tile coords
    // std::array<sf::Vector2f, 2> torchPos = {
    //     sf::Vector2f(tileSize_.x * 9, tileSize_.y * 5),
    //     sf::Vector2f(tileSize_.x * 11, tileSize_.y * 5)};

    // for (auto &pos : torchPos)
    // {
    //     Animation a;
    //     a.fps = TORCH_FPS;
    //     a.loadFromFiles(torchFolder, "torch_", TORCH_FRAMES);
    //     a.setScale(TORCH_SCALE);
    //     a.setPosition(pos.x, pos.y);
    //     torches_.push_back(std::move(a));
    // }

    decorations_ = std::make_unique<DecorationsManager>(
        templateCols_, templateRows_,
        tileSize_.x, tileSize_.y);

    // define your 5 layouts (tile‐coords) and matching texture keys
    decorations_->loadLayouts({/* layout #0: two torches */
                               {{{9, 5}, {11, 5}}},
                               /* layout #1: a little bone pile */
                               {{{9, 5}, {11, 5}}},
                               /* layout #2: a hanging flag */
                               {{{12, 8}}},
                               /* layout #4: scattered rubble */
                               {{{10, 14}}}},
                              {
                                  "assets/images/objects/torch_1.png",  // your Assets key for torch
                                  "assets/images/objects/flag_1.png",   // your key for bone sprite
                                  "assets/images/objects/keys_1_1.png", // key for flag texture
                                  "assets/images/objects/spiderweb.png" // key for rubble texture
                              });

    // generate the decorations for our starting chamber (0,0)
    decorations_->generateForChamber(curChamber_.x, curChamber_.y);

    //
    // 4) Torch shader (radius + falloff supplied, texture bound once)
    //
    if (!torchShader_.loadFromFile(Assets::getTorchFrag(), sf::Shader::Fragment))
        throw std::runtime_error("Failed to load torch shader");
    torchShader_.setUniform("radius", 100.f);
    torchShader_.setUniform("falloff", 400.f);
    torchShader_.setUniform("texture", sf::Shader::CurrentTexture);

    //
    // 5) Build dynamic backend & initial chamber
    //
    currentFloor_ = dungeon_.getFloor(dungeon_.getFloorNumber());
    currentFloor_->printFloor();
    curChamber_ = {0, 0};
    currentFloor_->visitChamber(0, 0);

    //
    // 6) Create hero & place off-center (room for mob/chest)
    //
    party_.push_back(std::make_unique<Fighter>("Hero"));
    hero_ = party_.back().get();
    hero_->initIdleFromSheet(
        Assets::getFighterIdlePath(),
        100, 100, 6, 24, 24, 6.f, 20.f);
    hud_.setUnit(hero_);

    auto b = hero_->getIdleSprite().getLocalBounds();
    hero_->setIdleOrigin(b.width / 2.f, b.height / 2.f);
    hero_->setIdlePosition(mapPxW / 2.f - tileSize_.x, mapPxH / 2.f);

    //
    // 7) Instantiate mobPool_ by counting 'M'-chambers
    //
    int mobCount = currentFloor_->getMobChamberCount();
    std::vector<std::string> types = {"skeleton1", "skeleton2", "skull", "vampire"};
    mobPool_.reserve(mobCount);
    for (int i = 0; i < mobCount; ++i)
    {
        auto &nm = types[i % types.size()];
        auto m = std::make_unique<Mob>(nm, 1, 0);
        m->initIdleFromFiles(
            Assets::getMobIdleFolder(nm),
            Assets::getMobIdleBase(nm),
            /*count=*/4, /*fps=*/6.f, /*size=*/75.f);
        // scale mob to match hero height
        auto hb = hero_->getIdleSprite().getLocalBounds();
        auto mb = m->getIdleSprite().getLocalBounds();
        float scale = hb.height / mb.height;
        m->setIdleScale(scale);
        mobPool_.push_back(std::move(m));
    }

    //
    // 8) Load dialogue JSON
    //
    dialogue_.layout(window_);
    dialogue_.loadDialogueFromFile("data/dialogue/dungeon/visit_chamber.json");

    step_ = tileSize_.x; // unused
}

void DungeonController::run()
{
    sf::Clock clk;
    while (window_.isOpen())
    {
        handleInput();
        float dt = clk.restart().asSeconds();
        for (auto &anim : torches_)
            anim.update(dt);
        hero_->updateIdle(dt);
        for (auto &m : mobPool_)
            m->updateIdle(dt);
        renderScene();
    }
}

void DungeonController::handleInput()
{
    sf::Event ev;
    while (window_.pollEvent(ev))
    {
        if (ev.type == sf::Event::Closed)
        {
            window_.close();
            return;
        }
        if (ev.type == sf::Event::KeyPressed)
        {
            int ox = curChamber_.x, oy = curChamber_.y;
            int nx = ox, ny = oy;
            auto room = currentFloor_->getChamber(ox, oy);
            if (room)
            {
                if (ev.key.code == sf::Keyboard::Left && room->getLeft())
                    nx--;
                if (ev.key.code == sf::Keyboard::Right && room->getRight())
                    nx++;
                if (ev.key.code == sf::Keyboard::Up && room->getUp())
                    ny--;
                if (ev.key.code == sf::Keyboard::Down && room->getDown())
                    ny++;
            }
            if (nx != ox || ny != oy)
            {
                curChamber_ = {nx, ny};
                currentFloor_->visitChamber(nx, ny);
                decorations_->generateForChamber(nx, ny);
                auto *c = currentFloor_->getChamber(nx, ny);
                
                if (c)
                {
                    std::cout
                        << "Chamber @(" << nx << "," << ny << ")\n"
                        << "UP      =" << c->getUp() << "\n"
                        << "DOWN    =" << c->getDown() << "\n"
                        << "LEFT    =" << c->getLeft() << "\n"
                        << "RIGHT   =" << c->getRight() << "\n";
                }

                // MOB chamber?
                if (c && c->getType() == 'M')
                {
                    currentMobIdx_ = nextMobIdx_;
                    nextMobIdx_ = (nextMobIdx_ + 1) % mobPool_.size();
                    std::cout << "[Mob] idx=" << currentMobIdx_
                              << " type=" << mobPool_[currentMobIdx_]->getName() << "\n";
                }
                // CHEST chamber?
                if (c && c->getType() == 'C')
                {
                    auto *ch = static_cast<ChestChamber *>(c);
                    if (ch->getIsOpened())
                    {
                        dialogue_.startDialogue("chest_already_opened");
                    }
                    else
                    {
                        dialogue_.startDialogue("chest_prompt");
                    }
                    // show dialogue
                    while (dialogue_.isActive())
                    {
                        sf::Event e2;
                        window_.pollEvent(e2);
                        dialogue_.handleInput(e2);
                        window_.clear();
                        drawBackground();
                        dialogue_.draw(window_);
                        window_.display();
                    }
                    // if we just opened it, call openChest()
                    if (!ch->getIsOpened() && dialogue_.getCurrentKey() == "chest_opened")
                        ch->openChest();

                    currentFloor_->visitChamber(nx, ny);
                    continue;
                }

                // REGEN chamber?
                if (c && c->getType() == 'R')
                {
                    auto *rg = static_cast<RegenChamber *>(c);
                    if (rg->getIsUsed())
                    {
                        dialogue_.startDialogue("regen_already_used");
                    }
                    else
                    {
                        dialogue_.startDialogue("regen_prompt");
                    }
                    while (dialogue_.isActive())
                    {
                        sf::Event e2;
                        window_.pollEvent(e2);
                        dialogue_.handleInput(e2);
                        window_.clear();
                        drawBackground();
                        dialogue_.draw(window_);
                        window_.display();
                    }
                    if (!rg->getIsUsed() && dialogue_.getCurrentKey() == "regen_used")
                        rg->regenerate();

                    currentFloor_->visitChamber(nx, ny);
                    continue;
                }

                std::cout << "Rank=" << dungeon_.getRank()
                          << " Floor=" << dungeon_.getFloorNumber() << "\n";
                std::cout << "Moved to (" << nx << "," << ny << ") Type="
                          << (c ? c->getType() : '?') << "\n";
                currentFloor_->printFloorRevealed();
            }
        }
    }
}

void DungeonController::drawBackground()
{
    // 1) Draw floor + dynamic objects + hero into sceneRT_
    sceneRT_.clear();
    for (auto &va : floorLayers_)
        sceneRT_.draw(va, &floorTex_);

    if (decorations_)
        decorations_->draw(sceneRT_);

    auto *r = currentFloor_->getChamber(curChamber_.x, curChamber_.y);
    if (r)
    {
        // above?
        if (!r->getUp())
        {
            horizontalDoorSpr_.setPosition(
                tileSize_.x * 10.5f, tileSize_.y * 5.f);
            sceneRT_.draw(horizontalDoorSpr_);
        }
        // below?
        if (!r->getDown())
        {
            horizontalDoorSpr_.setPosition(
                tileSize_.x * 10.5f, tileSize_.y * 10.0f);
            sceneRT_.draw(horizontalDoorSpr_);
        }
        // right?
        if (!r->getRight())
        {
            verticalDoorSpr_.setPosition(
                tileSize_.x * 14.0f, tileSize_.y * 7.5f);
            sceneRT_.draw(verticalDoorSpr_);
        }
        // left?
        if (!r->getLeft())
        {
            verticalDoorSpr_.setPosition(
                tileSize_.x * 7.f, tileSize_.y * 7.5f);
            sceneRT_.draw(verticalDoorSpr_);
        }
    }

    if (r)
    {
        char t = r->getType();
        if (t == 'M' && !mobPool_.empty())
        {
            auto &m = mobPool_[currentMobIdx_];
            constexpr float MOB_SCALE = 1.0f;
            m->setIdleScale(MOB_SCALE);
            m->setIdlePosition(
                hero_->getIdlePosition().x + tileSize_.x * 1.5f,
                hero_->getIdlePosition().y - tileSize_.y * 0.5f);
            m->drawIdle(sceneRT_);
        }
        else if (t == 'C')
        {
            auto *ch = static_cast<ChestChamber *>(r);
            sf::Sprite &spr = ch->getIsOpened()
                                  ? chestOpenSpr_
                                  : chestSpr_;
            spr.setPosition(
                hero_->getIdlePosition() + sf::Vector2f(tileSize_.x * 0.5f, 0));
            sceneRT_.draw(spr);
        }
        else if (t == 'R')
        {
            constexpr float REGEN_SCALE = 1.0f;
            regenSpr_.setScale(REGEN_SCALE, REGEN_SCALE);
            regenSpr_.setPosition(
                hero_->getIdlePosition() + sf::Vector2f(tileSize_.x * 1.5f, 0));
            sceneRT_.draw(regenSpr_);
        }
    }

    hero_->drawIdle(sceneRT_);
    for (auto &anim : torches_)
        anim.draw(sceneRT_);
    sceneRT_.display();

    // 2) Torch‐shader: compute hero's window‐pixel pos exactly as before
    auto h = hero_->getIdlePosition(); // map‐space coords
    // convert to window‐pixels using the same center+scale logic as we draw the RT
    auto winSz = window_.getSize();
    float mapPxW = float(templateCols_) * (tileSize_.x * 0.9f);
    float mapPxH = float(templateRows_) * tileSize_.y;
    constexpr float EXTRA_ZOOM = 1.4f;

    float lightX = (h.x - mapPxW / 2.f) * (mapScaleX_ * EXTRA_ZOOM) + winSz.x / 2.f;
    float lightY = (h.y - mapPxH / 2.f) * (mapScaleY_ * EXTRA_ZOOM) + winSz.y / 2.f;

    torchShader_.setUniform("lightPos", sf::Glsl::Vec2{lightX, lightY});

    // 3) Composite RT→window (centered + zoomed)
    window_.clear();
    window_.setView(window_.getDefaultView());

    sf::Sprite out(sceneRT_.getTexture());
    auto sz = sceneRT_.getTexture().getSize();
    out.setOrigin(sz.x / 2.f, sz.y / 2.f);
    auto ws = window_.getSize();
    out.setPosition(ws.x / 2.f, ws.y / 2.f);
    out.setScale(mapScaleX_ * EXTRA_ZOOM, mapScaleY_ * EXTRA_ZOOM);

    window_.draw(out, &torchShader_);
    hud_.update();
    hud_.draw(window_);
}

void DungeonController::renderScene()
{
    drawBackground();
    window_.display();
}

void DungeonController::renderMinimap() {}
