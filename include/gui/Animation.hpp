#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class Animation
{
public:
    std::vector<sf::Texture> frames;
    sf::Sprite sprite;
    float fps = 6.f;
    float elapsed = 0.f;

    sf::Vector2f baseScale;

    // load individual PNGs: folder + base name + index + extension
    void loadFromFiles(const std::string &folder,
                       const std::string &base,
                       int count,
                       const std::string &ext = ".png",
                       bool smooth = false)
    {
        frames.reserve(count);
        for (int i = 1; i <= count; i++)
        {
            sf::Texture tex;
            tex.loadFromFile(folder + "/" + base +
                             std::to_string(i) + ext);
            tex.setSmooth(smooth);
            frames.push_back(std::move(tex));
        }
        sprite.setTexture(frames[0]);
    }

    // Or load frames by slicing a sheet:
    void loadFromSheet(const sf::Texture &sheet,
                       int frameW, int frameH,
                       int count,
                       int subW, int subH,
                       bool smooth = false)
    {
        frames.reserve(count);
        sf::Image img = sheet.copyToImage();
        for (int i = 0; i < count; i++)
        {
            int sx = i * frameW + (frameW - subW) / 2;
            int sy = (frameH - subH) / 2;
            sf::Texture tex;
            tex.loadFromImage(img, {sx, sy, subW, subH});
            tex.setSmooth(smooth);
            frames.push_back(std::move(tex));
        }
        sprite.setTexture(frames[0]);
    }

    void setScale(float s) { sprite.setScale(s, s); }
    void setOrigScale(float s) { baseScale = {s, s}; }
    void setPosition(float x, float y) { sprite.setPosition(x, y); }

    sf::Vector2f getScale() const { return baseScale; }

    void update(float dt) {
        if (frames.empty()) return; 
    
        elapsed += dt;
        int idx = int(elapsed * fps) % frames.size(); 
        sprite.setTexture(frames[idx], true);
    }

    void draw(sf::RenderTarget &w)
    {
        w.draw(sprite);
    }

    sf::Vector2f getPosition() const { return sprite.getPosition(); }
};