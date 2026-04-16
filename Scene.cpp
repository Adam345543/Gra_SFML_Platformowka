#include "Scene.h"

Scene::Scene(std::string levelPath) {
    pixelMap.loadFromFile(levelPath);
}

void Scene::updateScene(sf::RenderWindow& window, sf::View& view) {
    for (auto it = coins.begin(); it != coins.end();) {
        if (player->getSprite().getGlobalBounds().intersects((*it)->getSprite().getGlobalBounds())) {
            it = coins.erase(it);
            gatheredCoins++;
        }
        else {
            it++;
        }
    }

    for (auto it = fruits.begin(); it != fruits.end();) {
        if (player->getSprite().getGlobalBounds().intersects((*it)->getSprite().getGlobalBounds()) && player->hp < 5) {
            player->hp++;
            it = fruits.erase(it);
        }
        else {
            it++;
        }
    }

    view.setCenter(sf::Vector2f(player->getSprite().getPosition().x, player->getSprite().getPosition().y));
    window.setView(view);

    if (coins.size() > 0) for (const auto& coin : coins) if (coin) coin->update();
    for (const auto& fruit : fruits) fruit->update();
    player->update();
    weapon->update();

    gatheredCoinString = std::to_string(gatheredCoins) + "/" + std::to_string(coinsNum);
    coinIndicatorText->update(player->getSprite().getPosition().x - 50.f, player->getSprite().getPosition().y - 200.f, gatheredCoinString);
    coinIndicator->setPosToLeftCorner(player->getSprite().getPosition().x + 30.f, player->getSprite().getPosition().y - 200.f);

    for (std::unique_ptr<EnemySlime>& slime : slimes) {
        if (slime) {
            slime->update();
            if (slime->hp <= 0 && slime->isDeadAnimFinished) {
                slime.reset();
            }
        }
    }
}

void Scene::clearMemory(int& selectedLevel, bool& isMemoryCleared, sf::View& view, sf::RenderWindow& window) {
    coins.clear();
    platforms.clear();
    background.clear();
    slimes.clear();
    fruits.clear();
    startSlimesPos.clear();
    player.reset();
    weapon.reset();
    isMemoryCleared = true;
    selectedLevel = -1;
    
    view = window.getDefaultView();
    window.setView(view);
}

void Scene::createGameObjects(sf::VideoMode& desktopMode, bool& isGuiEntered) {
    for (size_t x = 0; x < pixelMap.getSize().x; x++) {
        for (size_t y = 0; y < pixelMap.getSize().y; y++) {
            sf::Color pixel = pixelMap.getPixel(x, y);

            if (y % 2 == 0) background.push_back(std::make_unique<Background>(16 * 3 * x, 64 * 3 * y, tilesetPath, 32, 16, 16, 144));

            if (pixel == sf::Color::Black) {
                platforms.push_back(std::make_unique<Platform>(16 * 3 * x, 16 * 3 * y, tilesetPath));
            }

            if (pixel == sf::Color::Yellow) {
                coins.push_back(std::make_unique<Coin>(16 * 3 * x, 16 * 3 * y, coinPath));
            }

            if (pixel == sf::Color::Green) {
                startSlimesPos.push_back(sf::Vector2f(16 * 3 * x, 16 * 3 * y));
            }

            if (pixel == sf::Color::Red) {
                startPlayerPos.x = 16 * 3 * x;
                startPlayerPos.y = 16 * 3 * y;
            }

            if (pixel == sf::Color::Blue) {
                fruits.push_back(std::make_unique<Fruit>(16 * 3 * x, 16 * 3 * y, fruitPath));
            }
        }
    }
    player = std::make_unique<Player>(startPlayerPos.x, startPlayerPos.y, knightPath, platforms);
    weapon = std::make_unique<Weapon>(50, 100, weaponsPath, player);

    for (sf::Vector2f& startPos : startSlimesPos) {
        slimes.push_back(std::make_unique<EnemySlime>(startPos.x, startPos.y, slimePath, platforms, player, weapon));
    }

    coinsNum = coins.size();
    gatheredCoins = 0;
    coinIndicator = std::make_unique<Coin>(desktopMode.width - 50.f, 75.f, coinPath);
    coinIndicatorText = std::make_unique<GameText>(player->getSprite().getPosition().x - 20.f, player->getSprite().getPosition().y - 200.f, fontPath, gatheredCoinString);
    isGuiEntered = false;
}

void Scene::renderScene(sf::RenderWindow& window) {
    for (const auto& bgTile : background) window.draw(bgTile->getSprite());
    for (const auto& platform : platforms) window.draw(platform->getSprite());

    for (std::unique_ptr<EnemySlime>& slime : slimes) {
        if (slime) {
            slime->renderStats(window);
            window.draw(slime->getSprite());
        }
    }

    for (const auto& coin : coins) window.draw(coin->getSprite());
    for (const auto& fruit : fruits) window.draw(fruit->getSprite());

    window.draw(player->getSprite());
    window.draw(weapon->getSprite());
    window.draw(coinIndicator->getSprite());
    window.draw(coinIndicatorText->getText());
    player->renderStats(window);
}

void Scene::updateSceneContitions(bool& isGuiEntered, bool& isShowingWinLoseScreen, bool& isPlayerWin, bool& isMemoryCleared) {
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Escape)) {
        isMemoryCleared = false;
        isGuiEntered = true;
    }

    if (player->getSprite().getPosition().y >= 2048 || player->isDeadAnimFinished) {
        isGuiEntered = true;
        isShowingWinLoseScreen = true;
        isPlayerWin = false;
        isMemoryCleared = false;
        sf::sleep(sf::milliseconds(300));
    }

    if (gatheredCoins >= coinsNum) {
        isShowingWinLoseScreen = true;
        isPlayerWin = true;
        isGuiEntered = true;
        isMemoryCleared = false;
        sf::sleep(sf::milliseconds(300));
    }
}
