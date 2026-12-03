#include <SFML/Graphics.hpp>
using namespace sf;

int main() {
    RenderWindow window(VideoMode(800, 600),
        "Variant 23", Style::Titlebar | Style::Close);
    window.setFramerateLimit(60);
    int grades[3] = {80, 95, 70};
    RectangleShape bars[3];
    for (int i = 0; i < 3; i++) {
        int h = grades[i] * 3;
        bars[i].setSize(Vector2f(90, h));
        bars[i].setPosition(150 + 150 * i, 450 - h);
        bars[i].setFillColor(Color::Blue);
    }
    RectangleShape xAxis(Vector2f(500, 2));
    xAxis.setPosition(100, 450);
    xAxis.setFillColor(Color::Black);
    RectangleShape yAxis(Vector2f(2, 310));
    yAxis.setPosition(100, 140);
    yAxis.setFillColor(Color::Black);
    CircleShape circle(45);
    circle.setPosition(650, 160);
    circle.setFillColor(Color::Green);
    while (window.isOpen()) {
        Event event;
        while (window.pollEvent(event)) {
            if (event.type == Event::Closed ||
                (event.type == Event::KeyPressed &&
                 event.key.code == Keyboard::Escape)) {
                window.close();
                break;
            }
        }
        if (!window.isOpen()) break;
        window.clear(Color::White);
        window.draw(xAxis);
        window.draw(yAxis);
        for (int i = 0; i < 3; i++)
            window.draw(bars[i]);
        window.draw(circle);
        window.display();
    }
    return 0;
}
