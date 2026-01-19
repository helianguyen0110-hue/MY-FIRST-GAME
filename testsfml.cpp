#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;
using namespace sf;

// Cấu hình cửa sổ
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;

// Hàm vẽ thanh máu
void drawHealthBar(RenderWindow& window, float hp, float maxHp, float x, float y) {
    RectangleShape barContainer(Vector2f(200, 20));
    barContainer.setPosition({x, y});
    barContainer.setFillColor(Color(100, 100, 100));
    barContainer.setOutlineThickness(2);
    barContainer.setOutlineColor(Color::White);

    float hpPercent = hp / maxHp;
    if (hpPercent < 0) hpPercent = 0;
    
    RectangleShape hpBar(Vector2f(200 * hpPercent, 20));
    hpBar.setPosition({x, y});
    
    if (hpPercent > 0.5) hpBar.setFillColor(Color::Green);
    else if (hpPercent > 0.2) hpBar.setFillColor(Color::Yellow);
    else hpBar.setFillColor(Color::Red);

    window.draw(barContainer);
    window.draw(hpBar);
}

// Hàm căn giữa Text
void centerText(Text& text, float x, float y) {
    FloatRect textRect = text.getLocalBounds();
    text.setOrigin({textRect.position.x + textRect.size.x / 2.0f,
                    textRect.position.y + textRect.size.y / 2.0f});
    text.setPosition({x, y});
}

// Hàm căn giữa Sprite
void centerSprite(Sprite& sprite, float x, float y) {
    FloatRect spriteRect = sprite.getGlobalBounds();
    sprite.setPosition({x - spriteRect.size.x / 2.0f, y - spriteRect.size.y / 2.0f});
}

int main() {
    RenderWindow window(VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Jujutsu Kaisen: Final Showdown");
    window.setFramerateLimit(60);
    srand(static_cast<unsigned int>(time(0)));

    // --- 1. LOAD TÀI NGUYÊN ---
    Texture bgTex, gojoTex, sukunaTex, gojoDeathTex, sukunaDeathTex;
    Font font;

    try { font = Font("arial.ttf"); } catch (...) {}

    if (!bgTex.loadFromFile("background.jpg")) cout << "Thieu background" << endl;
    if (!gojoTex.loadFromFile("gojo.png")) return -1;
    if (!sukunaTex.loadFromFile("sukuna.png")) return -1;
    
    if (!gojoDeathTex.loadFromFile("gojo death.png")) gojoDeathTex = gojoTex;
    if (!sukunaDeathTex.loadFromFile("sukuna death.png")) sukunaDeathTex = sukunaTex;

    // --- 2. CẤU HÌNH SPRITE ---
    Sprite bgSprite(bgTex);
    Vector2u bgSize = bgTex.getSize();
    if (bgSize.x > 0) bgSprite.setScale({(float)WINDOW_WIDTH / bgSize.x, (float)WINDOW_HEIGHT / bgSize.y});

    // Sprite Sống
    Sprite gojoSprite(gojoTex);
    gojoSprite.setScale({0.4f, 0.4f});   
    gojoSprite.setPosition({50, 150});   

    Sprite sukunaSprite(sukunaTex);
    sukunaSprite.setScale({0.4f, 0.4f}); 
    sukunaSprite.setPosition({550, 150}); 

    // Sprite Chết
    Sprite gojoDeathSprite(gojoDeathTex);
    gojoDeathSprite.setScale({0.5f, 0.5f}); 

    Sprite sukunaDeathSprite(sukunaDeathTex);
    sukunaDeathSprite.setScale({0.5f, 0.5f});

    // --- GIAO DIỆN ---
    Text infoText(font);
    infoText.setCharacterSize(22);
    infoText.setFillColor(Color::White);
    infoText.setPosition({30, 470});
    infoText.setString("Tran chien bat dau!");

    Text resultText(font);
    resultText.setCharacterSize(60);
    resultText.setStyle(Text::Style::Bold);
    resultText.setOutlineColor(Color::Black);
    resultText.setOutlineThickness(3);

    Text nameGojo(font); nameGojo.setString("GOJO SATORU"); nameGojo.setCharacterSize(20);
    nameGojo.setPosition({50, 110}); nameGojo.setFillColor(Color::Cyan);
    nameGojo.setOutlineColor(Color::Black); nameGojo.setOutlineThickness(2);

    Text nameSukuna(font); nameSukuna.setString("RYOMEN SUKUNA"); nameSukuna.setCharacterSize(20);
    nameSukuna.setPosition({550, 110}); nameSukuna.setFillColor(Color::Red);
    nameSukuna.setOutlineColor(Color::Black); nameSukuna.setOutlineThickness(2);

    RectangleShape dialogueBox(Vector2f(780, 140));
    dialogueBox.setPosition({10, 450});
    dialogueBox.setFillColor(Color(0, 0, 0, 200)); 
    dialogueBox.setOutlineThickness(2);
    dialogueBox.setOutlineColor(Color::White);

    // --- 3. LOGIC GAME (Balance 200 HP) ---
    int gojoMaxHP = 100;
    int gojoHP = gojoMaxHP;

    int sukunaMaxHP = 200; // Sukuna 200 HP
    int sukunaHP = sukunaMaxHP;

    string message = "Tran chien sinh tu! Sukuna (200 HP) vs Gojo (100 HP)";
    bool playerTurn = true;
    bool gameOver = false;

    // VÒNG LẶP GAME
    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>()) window.close();

            // LƯỢT NGƯỜI CHƠI
            if (event->is<sf::Event::KeyPressed>() && !gameOver && playerTurn) {
                const auto& key = event->getIf<sf::Event::KeyPressed>();
                
                if (key && key->code == Keyboard::Key::Num1) { 
                    int dmg = 20 + rand() % 16; 
                    sukunaHP -= dmg;
                    message = "Gojo ban 'Tu'! Sukuna mat " + to_string(dmg) + " HP.";
                    playerTurn = false; 
                }
                else if (key && key->code == Keyboard::Key::Num2) { 
                    int heal = 15 + rand() % 6; 
                    gojoHP += heal;
                    if (gojoHP > gojoMaxHP) gojoHP = gojoMaxHP;
                    message = "Gojo dung RCT hoi " + to_string(heal) + " HP.";
                    playerTurn = false;
                }
                else if (key && key->code == Keyboard::Key::Num3) { 
                    message = "Gojo: 'Nah, I'd win' (Chay le)...";
                    gameOver = true;
                }
            }
            if (gameOver && event->is<sf::Event::KeyPressed>()) {
                const auto& key = event->getIf<sf::Event::KeyPressed>();
                if (key && key->code == Keyboard::Key::Enter) window.close();
            }
        }

        // LƯỢT BOSS
        if (!playerTurn && !gameOver && sukunaHP > 0) {
            int action = rand() % 100; 

            if (action < 60) { 
                int dmg = 10 + rand() % 11; 
                gojoHP -= dmg;
                message += "\nSukuna dung 'Dismantle'! Gojo mat " + to_string(dmg) + " HP.";
            } 
            else if (action < 85) { 
                int dmg = 30 + rand() % 16; 
                gojoHP -= dmg;
                message += "\nSUKUNA DUNG 'CLEAVE'! MAT " + to_string(dmg) + " HP!";
            } 
            else { 
                int heal = 10 + rand() % 11;
                sukunaHP += heal;
                if (sukunaHP > sukunaMaxHP) sukunaHP = sukunaMaxHP;
                message += "\nSukuna dung RCT hoi " + to_string(heal) + " HP.";
            }
            playerTurn = true; 
        }

        // LOGIC KẾT THÚC
        if (sukunaHP <= 0 && !gameOver) { 
            sukunaHP = 0; 
            message = "Sukuna da guc nga! Gojo WIN!\n(Bam Enter de thoat)"; 
            gameOver = true; 
        }
        if (gojoHP <= 0 && !gameOver) { 
            gojoHP = 0; 
            message = "Gojo da bi ha guc! Sukuna WIN!\n(Bam Enter de thoat)"; 
            gameOver = true; 
        }

        if (!gameOver && playerTurn) infoText.setString(message + "\n\n[1] Tan Cong   [2] Hoi Mau   [3] Bo Chay");
        else infoText.setString(message);

        // --- VẼ (RENDER) - LOGIC MỚI: TÁCH BIỆT HOÀN TOÀN ---
        window.clear(Color::Black);
        window.draw(bgSprite);

        if (gojoHP <= 0) {
            // TRƯỜNG HỢP GOJO THUA: Chỉ hiện Gojo Death, ẩn Sukuna sống
            centerSprite(gojoDeathSprite, WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f - 50);
            window.draw(gojoDeathSprite);
            
            resultText.setString("GOJO LOST");
            resultText.setFillColor(Color::Cyan);
            centerText(resultText, WINDOW_WIDTH / 2.0f, 100);
            window.draw(resultText);
        }
        else if (sukunaHP <= 0) {
            // TRƯỜNG HỢP SUKUNA THUA: Chỉ hiện Sukuna Death, ẩn Gojo sống
            centerSprite(sukunaDeathSprite, WINDOW_WIDTH / 2.0f, WINDOW_HEIGHT / 2.0f - 50);
            window.draw(sukunaDeathSprite);

            resultText.setString("SUKUNA LOST");
            resultText.setFillColor(Color::Red);
            centerText(resultText, WINDOW_WIDTH / 2.0f, 100);
            window.draw(resultText);
        }
        else {
            // TRƯỜNG HỢP ĐANG ĐÁNH NHAU: Hiện cả 2 người sống
            window.draw(gojoSprite);
            window.draw(nameGojo);
            drawHealthBar(window, gojoHP, gojoMaxHP, 50, 80); 

            window.draw(sukunaSprite);
            window.draw(nameSukuna);
            drawHealthBar(window, sukunaHP, sukunaMaxHP, 550, 80); 
        }

        window.draw(dialogueBox);
        window.draw(infoText);

        window.display();
    }
    return 0;
}