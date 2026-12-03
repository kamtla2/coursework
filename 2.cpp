#include <SFML/Graphics.hpp>
using namespace sf;
int main() {
    int grades[3] = {80, 95, 70};
    RectangleShape bars[3];
    for (int i = 0; i < 3; i++) {
        float h = static_cast<float>(grades[i] * 3);
        bars[i].setSize({90.f, h});
        bars[i].setPosition({150.f + 150.f * i, 450.f - h});
        bars[i].setFillColor(Color::Blue);
    }
    RectangleShape xAxis({500.f, 2.f});
    xAxis.setPosition({100.f, 450.f});
    xAxis.setFillColor(Color::Black);
    RectangleShape yAxis({2.f, 310.f});
    yAxis.setPosition({100.f, 140.f});
    yAxis.setFillColor(Color::Black);
    CircleShape circle(45.f);
    circle.setPosition({650.f, 160.f});
    circle.setFillColor(Color::Green);
    RenderTexture rt({800, 600});
    rt.clear(Color::White);
    rt.draw(xAxis);
    rt.draw(yAxis);
    for (int i = 0; i < 3; i++) {
        rt.draw(bars[i]);
    }
    rt.draw(circle);
    rt.display();
    if (!rt.getTexture().copyToImage().saveToFile("sfml_result.png")) {
        return 1;
    }
    return 0;
}
