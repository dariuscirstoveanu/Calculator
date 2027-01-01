#include <SFML/Graphics.hpp>
#include <string>
#include <windows.h>
#include <dwmapi.h>
using namespace std;
using namespace sf;

void txt(RenderWindow& window, const Font& font, const Color& color, const string& word, Vector2f pos){
    Text text(font);
    text.setCharacterSize(24);
    text.setFillColor(color);
    text.setString(word);

    FloatRect b = text.getLocalBounds();
    text.setOrigin({b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f});
    text.setPosition(pos);

    window.draw(text);
}

void Square_shape(RenderWindow& window, const Color& color, Vector2f pos){
    RectangleShape square({100.f, 100.f});
    square.setFillColor(color);
    square.setOutlineThickness(-4.f);
    square.setOutlineColor(Color::Black);
    square.setPosition(pos);
    window.draw(square);
}

void Rectang_shape(RenderWindow& window, const Color& color, float latime, float inaltime, Vector2f pos){
    RectangleShape rectangle({latime, inaltime});
    rectangle.setFillColor(color);
    rectangle.setOutlineThickness(-4.f);
    rectangle.setOutlineColor(Color::Black);
    rectangle.setPosition(pos);
    window.draw(rectangle);
}

void desenare_Butoane(RenderWindow& window){
    for(float i = 75; i <= 425; i += 175)
            for(float j = 250; j <= 625; j += 125)
                Square_shape(window, Color::White, {i, j});
}

void desenare_text(RenderWindow& window, const Font& font){
    int m = 7;
    for(float j = 375; j <= 625; j += 125){
            for(float i = 75; i <= 425; i += 175){
                txt(window, font, Color::Black, to_string(m), {i + 50, j + 50});
                m++;
            }
            m -= 6;
        }
    txt(window, font, Color::Black, "+", {125.f, 300.f});
    txt(window, font, Color::Black, "-", {300.f, 300.f});
    txt(window, font, Color::Black, "0", {475.f, 300.f});
}

void apasare(Vector2f mouse, string& afisaj){
    const string butoane[12] = {"+", "-", "0",
                                 "7", "8", "9",
                                 "4", "5", "6",
                                 "1", "2", "3"};
    for(int i = 0; i < 12; i++){
        FloatRect buton({75.f + (i % 3) * 175.f, 250.f + (i / 3) * 125.f}, {100.f, 100.f});
        if(buton.contains(mouse) && afisaj.size() < 18)
            afisaj += butoane[i];
    }
}

long long calculeaza(const string& s){
    long long total = 0;
    int semn = 1;
    string nr = "";
    string expresie = s + "+";
    for(int i = 0; i < (int)expresie.size(); i++){
        char c = expresie[i];
        if(c == '+' || c == '-'){
            if(!nr.empty()){
                total += semn * stoll(nr);
                nr = "";
            }
            if(c == '+')
                semn = 1;
            else
                semn = -1;
        }
        else
            nr += c;
    }
    return total;
}

int main(){
    RenderWindow window(VideoMode({600, 800}), "Calculator");
    HWND hwnd = window.getNativeHandle();
    BOOL dark = TRUE;
    DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
    COLORREF gri = RGB(32, 32, 32);
    DwmSetWindowAttribute(hwnd, 35, &gri, sizeof(gri));
    Font font("assets/LiberationSans-Regular.ttf");
    Image icon("assets/icon.png");
    string afisaj = "";
    window.setIcon(icon.getSize(), icon.getPixelsPtr());
    while(window.isOpen()){
        while(const optional event = window.pollEvent()){
            if(event->is<Event::Closed>())
                window.close();
            if(const auto* click = event ->getIf<Event::MouseButtonPressed>()){
                if(click ->button == Mouse::Button::Left)
                    apasare(window.mapPixelToCoords(click->position), afisaj);   
            }
            if(const auto* tasta = event->getIf<Event::KeyPressed>()){
                if(tasta->code == Keyboard::Key::Enter)
                    afisaj = to_string(calculeaza(afisaj));
                if(tasta->code == Keyboard::Key::Escape)
                    afisaj = "";
            }
        }
        window.clear(Color::White);
        Rectang_shape(window, Color::White, 450, 150, {75.f, 75.f});
        txt(window, font, Color::Black, afisaj, {300.f, 150.f});
        desenare_Butoane(window);
        desenare_text(window, font);
        window.display();
    }
}