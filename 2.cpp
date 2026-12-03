#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <cmath>
using namespace sf;
void drawThickLine(RenderTarget& target, Vector2f p1, Vector2f p2, float thickness, Color color) {
    Vector2f diff = p2 - p1;
    float length = std::sqrt(diff.x * diff.x + diff.y * diff.y);
    if (length == 0) return;
    float angle = std::atan2(diff.y, diff.x) * 180.f / 3.14159265f;
    RectangleShape line({length, thickness});
    line.setOrigin({0.f, thickness / 2.f});
    line.setPosition(p1);
    line.setRotation(degrees(angle));
    line.setFillColor(color);
    target.draw(line);
}
void drawChar(RenderTarget& target, char c, Vector2f pos, float w, float h, float t, Color col) {
    float x = pos.x, y = pos.y, mx = x + w / 2.f, my = y + h / 2.f, rx = x + w, by = y + h;
    auto seg = [&](Vector2f a, Vector2f b) { drawThickLine(target, a, b, t, col); };
    switch (c) {
        case '0': seg({x,y},{rx,y}); seg({rx,y},{rx,by}); seg({rx,by},{x,by}); seg({x,by},{x,y}); break;
        case '1': seg({mx,y},{mx,by}); seg({x+w*0.2f,y+h*0.2f},{mx,y}); break;
        case '2': seg({x,y},{rx,y}); seg({rx,y},{rx,my}); seg({rx,my},{x,my}); seg({x,my},{x,by}); seg({x,by},{rx,by}); break;
        case '3': seg({x,y},{rx,y}); seg({rx,y},{rx,by}); seg({x,my},{rx,my}); seg({x,by},{rx,by}); break;
        case '5': seg({rx,y},{x,y}); seg({x,y},{x,my}); seg({x,my},{rx,my}); seg({rx,my},{rx,by}); seg({rx,by},{x,by}); break;
        case '7': seg({x,y},{rx,y}); seg({rx,y},{mx,by}); break;
        case '8': seg({x,y},{rx,y}); seg({rx,y},{rx,by}); seg({rx,by},{x,by}); seg({x,by},{x,y}); seg({x,my},{rx,my}); break;
        case '9': seg({rx,my},{x,my}); seg({x,my},{x,y}); seg({x,y},{rx,y}); seg({rx,y},{rx,by}); seg({rx,by},{x,by}); break;
        case '.': { CircleShape dot(t * 0.8f); dot.setPosition({mx - t*0.8f, by - t*1.6f}); dot.setFillColor(col); target.draw(dot); break; }
        case ':': {
            CircleShape d1(t * 0.7f), d2(t * 0.7f);
            d1.setPosition({mx - t*0.7f, y + h*0.3f}); d1.setFillColor(col);
            d2.setPosition({mx - t*0.7f, y + h*0.7f}); d2.setFillColor(col);
            target.draw(d1); target.draw(d2); break;
        }
        case 'A': seg({x,by},{mx,y}); seg({mx,y},{rx,by}); seg({x+w*0.2f,my+h*0.1f},{rx-w*0.2f,my+h*0.1f}); break;
        case 'C': seg({rx,y},{x,y}); seg({x,y},{x,by}); seg({x,by},{rx,by}); break;
        case 'D': seg({x,y},{x,by}); seg({x,y},{rx-w*0.2f,y}); seg({rx-w*0.2f,y},{rx,y+h*0.2f}); seg({rx,y+h*0.2f},{rx,by-h*0.2f}); seg({rx,by-h*0.2f},{rx-w*0.2f,by}); seg({rx-w*0.2f,by},{x,by}); break;
        case 'E': seg({rx,y},{x,y}); seg({x,y},{x,by}); seg({x,by},{rx,by}); seg({x,my},{rx-w*0.2f,my}); break;
        case 'G': seg({rx,y},{x,y}); seg({x,y},{x,by}); seg({x,by},{rx,by}); seg({rx,by},{rx,my}); seg({rx,my},{mx,my}); break;
        case 'I': seg({mx,y},{mx,by}); seg({x+w*0.2f,y},{rx-w*0.2f,y}); seg({x+w*0.2f,by},{rx-w*0.2f,by}); break;
        case 'L': seg({x,y},{x,by}); seg({x,by},{rx,by}); break;
        case 'M': seg({x,by},{x,y}); seg({x,y},{mx,my}); seg({mx,my},{rx,y}); seg({rx,y},{rx,by}); break;
        case 'N': seg({x,by},{x,y}); seg({x,y},{rx,by}); seg({rx,by},{rx,y}); break;
        case 'O': seg({x,y},{rx,y}); seg({rx,y},{rx,by}); seg({rx,by},{x,by}); seg({x,by},{x,y}); break;
        case 'P': seg({x,by},{x,y}); seg({x,y},{rx,y}); seg({rx,y},{rx,my}); seg({rx,my},{x,my}); break;
        case 'R': seg({x,by},{x,y}); seg({x,y},{rx,y}); seg({rx,y},{rx,my}); seg({rx,my},{x,my}); seg({mx,my},{rx,by}); break;
        case 'S': seg({rx,y},{x,y}); seg({x,y},{x,my}); seg({x,my},{rx,my}); seg({rx,my},{rx,by}); seg({rx,by},{x,by}); break;
        case 'T': seg({x,y},{rx,y}); seg({mx,y},{mx,by}); break;
        case 'U': seg({x,y},{x,by}); seg({x,by},{rx,by}); seg({rx,by},{rx,y}); break;
        case 'V': seg({x,y},{mx,by}); seg({mx,by},{rx,y}); break;
        case 'Y': seg({x,y},{mx,my}); seg({rx,y},{mx,my}); seg({mx,my},{mx,by}); break;
        default: break;
    }
}
void drawText(RenderTarget& target, const std::string& text, Vector2f pos, float charW, float charH, float thickness, Color col) {
    float spacing = charW * 1.45f;
    for (size_t i = 0; i < text.size(); ++i) {
        if (text[i] != ' ') {
            drawChar(target, text[i], {pos.x + i * spacing, pos.y}, charW, charH, thickness, col);
        }
    }
}
int main() {
    const unsigned int W = 800;
    const unsigned int H = 600;
    RenderTexture rt({W, H});
    rt.clear(Color(248, 250, 252));
    RectangleShape card({720.f, 520.f});
    card.setPosition({40.f, 40.f});
    card.setFillColor(Color::White);
    card.setOutlineThickness(1.5f);
    card.setOutlineColor(Color(226, 232, 240));
    rt.draw(card);
    drawText(rt, "STUDENT GPA COMPARISON", {75.f, 68.f}, 12.f, 20.f, 2.8f, Color(30, 41, 59));
    drawText(rt, "VARIANT 23", {75.f, 100.f}, 8.f, 13.f, 2.0f, Color(100, 116, 139));
    CircleShape badge(26.f);
    badge.setPosition({665.f, 62.f});
    badge.setFillColor(Color(220, 252, 231));
    badge.setOutlineThickness(2.5f);
    badge.setOutlineColor(Color(22, 163, 74));
    rt.draw(badge);
    drawText(rt, "TOP", {676.f, 75.f}, 6.f, 10.f, 1.8f, Color(21, 128, 61));
    drawText(rt, "90", {679.f, 90.f}, 7.f, 11.f, 2.0f, Color(21, 128, 61));
    float baseY = 470.f;
    float leftX = 120.f;
    float rightX = 630.f;
    float scale = 3.0f;
    int ticks[5] = {0, 25, 50, 75, 100};
    std::string tickLabels[5] = {"0", "25", "50", "75", "100"};
    for (int i = 0; i < 5; ++i) {
        float y = baseY - ticks[i] * scale;
        RectangleShape gridLine({rightX - leftX, 1.f});
        gridLine.setPosition({leftX, y});
        gridLine.setFillColor(i == 0 ? Color(71, 85, 105) : Color(226, 232, 240));
        rt.draw(gridLine);
        float labelX = leftX - 15.f - tickLabels[i].size() * 11.f;
        drawText(rt, tickLabels[i], {labelX, y - 6.f}, 7.f, 12.f, 1.8f, Color(100, 116, 139));
    }
    drawThickLine(rt, {leftX, baseY}, {leftX, 150.f}, 2.2f, Color(51, 65, 85));
    drawThickLine(rt, {leftX, baseY}, {rightX, baseY}, 2.2f, Color(51, 65, 85));
    struct StudentBar {
        std::string name;
        std::string scoreLabel;
        float gpa;
        bool isTop;
    };
    StudentBar data[3] = {
        {"AYAN", "90.0", 90.f, true},
        {"DANA", "85.0", 85.f, false},
        {"ALI",  "90.0", 90.f, true}
    };
    for (int i = 0; i < 3; ++i) {
        float barW = 95.f;
        float barH = data[i].gpa * scale;
        float barX = 175.f + i * 155.f;
        float barY = baseY - barH;
        RectangleShape shadow({barW, barH});
        shadow.setPosition({barX + 4.f, barY + 4.f});
        shadow.setFillColor(Color(226, 232, 240));
        rt.draw(shadow);
        RectangleShape bar({barW, barH});
        bar.setPosition({barX, barY});
        if (data[i].isTop) {
            bar.setFillColor(Color(37, 99, 235));
            bar.setOutlineThickness(2.5f);
            bar.setOutlineColor(Color(22, 163, 74));
        } else {
            bar.setFillColor(Color(96, 165, 250)); 
        }
        rt.draw(bar);
        float valX = barX + (barW - data[i].scoreLabel.size() * 12.5f) / 2.f;
        drawText(rt, data[i].scoreLabel, {valX, barY - 24.f}, 9.f, 15.f, 2.2f,
                 data[i].isTop ? Color(22, 163, 74) : Color(51, 65, 85));
        float nameX = barX + (barW - data[i].name.size() * 13.f) / 2.f;
        drawText(rt, data[i].name, {nameX, baseY + 18.f}, 9.5f, 16.f, 2.2f, Color(30, 41, 59));
    }
    rt.display();
    if (!rt.getTexture().copyToImage().saveToFile("sfml_result.png")) {
        return 1;
    }
    return 0;
}
