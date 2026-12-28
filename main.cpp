#include <SFML/Graphics.hpp>
#include <string>
#include <ctime>
#include <sstream>
#include <iomanip>
#include <vector>
#include <algorithm>

#include "HomeScreen.hpp"
#include "MusicScreen.hpp"
#include "SettingsScreen.hpp"


struct Notification {
    std::string text;
    float timer = 0.f;
    float lifetime = 5.f;

    float y = -80.f;
};

std::vector<Notification> notifications;

void addNotification(std::vector<Notification>& list, const std::string& msg) {
    Notification n;

    n.text = msg;
    n.timer = 5.f;
    n.lifetime = 5.f;
    n.y = -80.f;

    list.push_back(n);
}

enum class Ekran {
    Home,
    Music,
    Settings
};

enum class Tema {
    Glass,
    Dark,
    AMOLED
};

int main()
{
    sf::RenderWindow prozor(sf::VideoMode({ 1920, 1080 }), "Smart Mirror");
    prozor.setFramerateLimit(60);
    const float screenWidth = 1920.f;
    const float screenHeight = 1080.f;

    const float sidebarWidth = 280.f;

    const float contentLeft = sidebarWidth + 80.f;
    const float contentRight = screenWidth - 80.f;
    const float contentCenter = (contentLeft + contentRight) / 2.f;

    const float cardWidth = 500.f;
    const float cardHeight = 250.f;
    const float cardGap = 50.f;

    const float cardsTotalWidth = cardWidth * 2.f + cardGap;
    const float cardsStartX = contentCenter - cardsTotalWidth / 2.f;
    const float cardsY = 650.f;

    sf::Font font;
    if (!font.openFromFile("Roboto-VariableFont_wdth,wght.ttf"))
        return -1;

    Ekran trenutniEkran = Ekran::Home;
    Tema trenutnaTema = Tema::Glass;
    int brightness = 70;

    int selectedSetting = 0;

    float transitionOffset = 0.f;
    bool transitioning = false;
    Ekran nextScreen = Ekran::Home;

    sf::Text versionText(font);
    versionText.setCharacterSize(16);
    sf::Text sat(font);       
    sat.setCharacterSize(120);
    sf::Text naslov(font);    
    naslov.setCharacterSize(40);
    sf::Text weather(font);   
    weather.setCharacterSize(40);
    sf::Text music(font);     
    music.setCharacterSize(40);
    sf::Text status(font);    
    status.setCharacterSize(30);
    sf::Text datum(font);
    sf::Text subtitle(font);
    sf::Text weatherTitle(font);
    weatherTitle.setCharacterSize(30);
    datum.setCharacterSize(42);
    sf::Text settingsMenu(font);
    settingsMenu.setCharacterSize(40);
    sf::Text musicTitle(font);
    musicTitle.setCharacterSize(30);

    sf::RectangleShape albumCover({120.f, 120.f});
    albumCover.setFillColor(sf::Color(255, 255, 255, 18));
    albumCover.setOutlineThickness(1.f);
    albumCover.setOutlineColor(sf::Color(255, 255, 255, 60));
    sf::Text songtitle(font);
    songtitle.setCharacterSize(28);
    songtitle.setFillColor(sf::Color::White);
    sf::Text artist(font);
    artist.setCharacterSize(22);
    artist.setFillColor(sf::Color(180, 180, 180));
    sf::Text controls(font);
    controls.setCharacterSize(34);
    controls.setFillColor(sf::Color::White);
    sf::Color inactive(120,120, 120);
    sf::Color active(255, 255, 255);

    sf::Text navHome(font);     
    sf::Text navMusic(font);    
    sf::Text navSettings(font);
    navHome.setCharacterSize(35);
    navMusic.setCharacterSize(35);
     navSettings.setCharacterSize(35);
    navHome.setFillColor(inactive);
    navMusic.setFillColor(inactive);
    navSettings.setFillColor(inactive);

   navHome.setString("○ HOME");
navMusic.setString("○ MUSIC");
navSettings.setString("○ SETTINGS");
musicTitle.setString("Music");
musicTitle.setFillColor(sf::Color::White);

if(trenutniEkran == Ekran::Home)
    navHome.setString("● HOME");

if(trenutniEkran == Ekran::Music)
    navMusic.setString("● MUSIC");

if(trenutniEkran == Ekran::Settings)
    navSettings.setString("● SETTINGS");

    if(trenutniEkran == Ekran::Home){
        navHome.setString("● HOME");
        navHome.setFillColor(active);
    }

    if(trenutniEkran == Ekran::Music){
        navMusic.setString("● MUSIC");
        navMusic.setFillColor(active);
    }

    if(trenutniEkran == Ekran::Settings){
        navSettings.setString("● SETTINGS");
        navSettings.setFillColor(active);
    }
    

    sf::RectangleShape panel({ 1200.f, 700.f });
    panel.setOutlineThickness(2.f);
    panel.setOutlineColor(sf::Color(255, 255, 255, 50));

    sf::RectangleShape sidebarline({2.f, 350.f});
    sidebarline.setFillColor(sf::Color(255, 255, 255, 50));
    sidebarline.setPosition({250.f, 300.f});

    sf::RectangleShape sidebarInfoDivider({150.f, 1.f});
    sidebarInfoDivider.setFillColor(sf::Color(255, 255, 255, 35));
    sidebarInfoDivider.setPosition({68.f, 700.f});

    sf::RectangleShape navIndicator({4.f, 42.f});
    navIndicator.setFillColor(sf::Color::White);
    navIndicator.setPosition({48.f, 300.f});

    float navIndicatorY = 300.f;

    sf::RectangleShape headerDivider({900.f, 1.f});
    headerDivider.setFillColor(sf::Color(255, 255, 255, 35));
    headerDivider.setPosition({
        contentCenter - 450.f,
        465.f
    });

    sf::RectangleShape weatherPanel({cardWidth, cardHeight});
    weatherTitle.setCharacterSize(28);

    sf::RectangleShape musicPanel({cardWidth, cardHeight});
    musicPanel.setFillColor(sf::Color(255, 255, 255, 14));
    musicPanel.setOutlineThickness(1.f);
    musicPanel.setOutlineColor(sf::Color(255, 255, 255, 40));

    

    sf::Text weatherTemp(font);
    weatherTemp.setCharacterSize(70);

    sf::Text weatherInfo(font);
    weatherInfo.setCharacterSize(24);

    weatherPanel.setFillColor(sf::Color(255,255,255,14));
    weatherPanel.setOutlineThickness(1.f);
    weatherPanel.setOutlineColor(sf::Color(255,255,255,40));

    sf::Clock clock;

    while (prozor.isOpen())
    {
        float dt = clock.restart().asSeconds();

        while (const auto event = prozor.pollEvent())
        {
            
            if (event->is<sf::Event::Closed>())
                prozor.close();

            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if(trenutniEkran == Ekran::Settings)
{
    if(key->code == sf::Keyboard::Key::Up)
    {
        if(selectedSetting > 0)
            selectedSetting--;
    }

    if(key->code == sf::Keyboard::Key::Down)
    {
        if(selectedSetting < 2)
            selectedSetting++;
    }

    if(key->code == sf::Keyboard::Key::Enter)
    {
        if(selectedSetting == 0)
        {
            if(trenutnaTema == Tema::Glass)
                trenutnaTema = Tema::Dark;
            else if(trenutnaTema == Tema::Dark)
                trenutnaTema = Tema::AMOLED;
            else
                trenutnaTema = Tema::Glass;

            addNotification(notifications, "Theme changed");
        }

        if(selectedSetting == 1)
        {
            brightness += 10;

            if(brightness > 100)
                brightness = 0;

            addNotification(
                notifications,
                "Brightness: " + std::to_string(brightness) + "%"
            );
        }

        if(selectedSetting == 2)
        {
            addNotification(
                notifications,
                "Notifications test"
            );
        }
    }
}
                if (key->code == sf::Keyboard::Key::Add || key->code == sf::Keyboard::Key::Equal) {
                    if (brightness < 100) {
                        brightness += 5;
                    }
                }
                if (key->code == sf::Keyboard::Key::N) {
                    addNotification(notifications, "Test notification");
                }
                if (key->code == sf::Keyboard::Key::Subtract || key->code == sf::Keyboard::Key::Hyphen) {
                    if (brightness > 0) {
                        brightness -= 5;
                    }
                }

                if (key->code == sf::Keyboard::Key::T) {
                    if (trenutnaTema == Tema::Glass) {
                        trenutnaTema = Tema::Dark;
                    }
                    else if (trenutnaTema == Tema::Dark) {
                        trenutnaTema = Tema::AMOLED;
                    }
                    else {
                        trenutnaTema = Tema::Glass;
                    }
                }
                if (key->code == sf::Keyboard::Key::Escape)
                    prozor.close();

                if (key->code == sf::Keyboard::Key::Right && !transitioning)
                {
                    if (trenutniEkran == Ekran::Home)
                        nextScreen = Ekran::Music;
                    else if (trenutniEkran == Ekran::Music)
                        nextScreen = Ekran::Settings;
                    else
                        nextScreen = Ekran::Home;

                    transitioning = true;
                }

                if (key->code == sf::Keyboard::Key::Left)
                {
                    if (trenutniEkran == Ekran::Settings)
                        nextScreen = Ekran::Music;
                    else if (trenutniEkran == Ekran::Music)
                        nextScreen = Ekran::Home;
                    else
                        nextScreen = Ekran::Settings;

                    transitioning = true;
                }
            }
        }

       
        for (auto& n : notifications) {
            n.timer -= dt;
            if(n.y < 20.f){
                n.y += 300.f * dt;

                if(n.y > 20.f){
                    n.y = 20.f;
                }
            }
            if(n.timer < 1.f){
                n.y -= 120.f * dt;
            }
        }

        if(transitioning){
            transitionOffset += 1800.f * dt;
            if(transitionOffset >= prozor.getSize().x){
                trenutniEkran = nextScreen;
                transitionOffset = 0.f;
                transitioning = false;
            }
        }

        float targetIndicatorY = 300.f;

        if(trenutniEkran == Ekran::Music){
            targetIndicatorY = 390.f;
        }

        if(trenutniEkran == Ekran::Settings){
            targetIndicatorY = 480.f;
        }

        navIndicatorY += (targetIndicatorY - navIndicatorY) * std::min(1.f, 12.f * dt);

        navIndicator.setPosition({48.f, navIndicatorY});

        notifications.erase(
            std::remove_if(
                notifications.begin(),
                notifications.end(),
                [](const Notification& n) {
                    return n.timer <= 0.f;
                }
            ),
            notifications.end()
        );


        std::time_t sad = std::time(nullptr);
        std::tm* local = std::localtime(&sad);

        std::stringstream vrijemeStr;
        vrijemeStr << std::setw(2) << std::setfill('0') << local->tm_hour << ":"
                   << std::setw(2) << std::setfill('0') << local->tm_min;

        sat.setString(vrijemeStr.str());
        auto clockBounds = sat.getLocalBounds();
        sat.setOrigin({
            clockBounds.position.x + clockBounds.size.x / 2.f,
            clockBounds.position.y + clockBounds.size.y / 2.f
        });
        const char* dani[] = {
            "Sunday",
            "Monday",
            "Tuesday",
            "Wednesday",
            "Thursday",
            "Friday",
            "Saturday"
        };


        

        const char* mjeseci[] = {
            "January",
            "February",
            "March",
            "April",
            "May",
            "June",
            "July",
            "August",
            "September",
            "October",
            "November",
            "December"
        };


    std::string datumString =
        std::string(dani[local->tm_wday]) +
        "\n" +
        mjeseci[local->tm_mon] +
        " " +
        std::to_string(local->tm_mday) +
        ", " +
        std::to_string(local->tm_year + 1900);

        datum.setString(datumString);

        auto dateBounds = datum.getLocalBounds();
        datum.setOrigin({
            dateBounds.position.x + dateBounds.size.x / 2.f,
            dateBounds.position.y + dateBounds.size.y / 2.f
        });

        music.setString("MUSIC\n\nNo song playing");

        weatherTitle.setString("Weather");
        weatherTemp.setString("22 C");
        weatherInfo.setString(
            "Sunny\n"
            "Humidity\n"
            "Wind: 8 km/h"
        );
        songtitle.setString("No song playing");
        artist.setString("Waiting for Spotify...");
        controls.setString("<    PLAY   >");
        weatherPanel.setPosition({cardsStartX, cardsY});
        musicPanel.setPosition({cardsStartX + cardWidth + cardGap, cardsY});
        albumCover.setPosition({musicPanel.getPosition().x + 25.f, musicPanel.getPosition().y + 55.f});
        songtitle.setPosition({musicPanel.getPosition().x + 170.f, musicPanel.getPosition().y + 60.f});
        artist.setPosition({musicPanel.getPosition().x + 170.f, musicPanel.getPosition().y + 100.f});
        controls.setPosition({musicPanel.getPosition().x + 120.f, musicPanel.getPosition().y + 190.f});
        weatherTitle.setPosition({weatherPanel.getPosition().x + 25.f, weatherPanel.getPosition().y + 20.f});
        musicTitle.setPosition({musicPanel.getPosition().x + 25.f, musicPanel.getPosition().y + 20.f});
        weatherTemp.setPosition({weatherPanel.getPosition().x + 25.f, weatherPanel.getPosition().y + 70.f});
        weatherInfo.setPosition({weatherPanel.getPosition().x + 25.f, weatherPanel.getPosition().y + 155.f});
        
        std::string imeTeme;
        switch (trenutnaTema) {
            case Tema::Glass:  imeTeme = "Glass";  break;
            case Tema::Dark:   imeTeme = "Dark";   break;
            case Tema::AMOLED: imeTeme = "AMOLED"; break;
        }

        status.setString("TEMA: " + imeTeme + "\nBrightness: " + std::to_string(brightness) + "%");
    
        
        
        std::string settingsString;

        settingsString += (selectedSetting == 0 ? "> " : " ");
        settingsString+="Theme\n";

        settingsString += (selectedSetting == 1 ? "> " : " ");
        settingsString += "Brightness\n";

        settingsString += (selectedSetting == 2 ? "> " : " ");
        settingsString += "Notifications";
        settingsMenu.setString(settingsString);

        navHome.setString("HOME");
        navMusic.setString("MUSIC");
        navSettings.setString("SETTINGS");

        navHome.setFillColor(sf::Color(120, 120, 120));
        navMusic.setFillColor(sf::Color(120, 120, 120));
        navSettings.setFillColor(sf::Color(120, 120, 120));


        sf::Color pozadina;
        sf::Color bojaPanela;
        sf::Color bojaTeksta;

        switch (trenutnaTema) {
            case Tema::Glass:
                pozadina = sf::Color(10, 10, 10);
                bojaPanela = sf::Color(255, 255, 255, 12);
                bojaTeksta = sf::Color::White;
                break;

            case Tema::Dark:
                pozadina = sf::Color(35, 35, 35);
                bojaPanela = sf::Color(80, 80, 80, 180);
                bojaTeksta = sf::Color::White;
                break;

            case Tema::AMOLED:
                pozadina = sf::Color::Black;
                bojaPanela = sf::Color(15, 15, 15);
                bojaTeksta = sf::Color::White;
                break;
        }

        panel.setFillColor(bojaPanela);

        sat.setFillColor(
            sf::Color(
                bojaTeksta.r,
                bojaTeksta.g,
                bojaTeksta.b,
                static_cast<std::uint8_t>(brightness * 2.55f)
            )
        );
        naslov.setFillColor(bojaTeksta);
        weather.setFillColor(bojaTeksta);
        music.setFillColor(bojaTeksta);
        datum.setFillColor(bojaTeksta);

        if (trenutniEkran == Ekran::Home) {
            navHome.setFillColor(sf::Color::White);
            
        }    
        if (trenutniEkran == Ekran::Music)    navMusic.setFillColor(sf::Color::White);
        if (trenutniEkran == Ekran::Settings) navSettings.setFillColor(sf::Color::White);

        // Pozicioniranje
        sf::Vector2u velicina = prozor.getSize();


        panel.setPosition({
            velicina.x / 2.f - panel.getSize().x / 2.f - transitionOffset,
            velicina.y / 2.f - panel.getSize().y / 2.f
        });
        versionText.setString("Smart Mirror OS v1.0");
        versionText.setPosition({20.f, velicina.y - 30.f});
        versionText.setFillColor(sf::Color(180,180, 180));

        sat.setPosition({
            contentCenter - transitionOffset,
            160.f
        });

        datum.setPosition({
            contentCenter - transitionOffset,
            315.f
        });

naslov.setPosition({
    velicina.x / 2.f - 120.f,
    430.f
});

subtitle.setPosition({
    velicina.x / 2.f - 60.f,
    510.f
});

weather.setPosition({
    weatherPanel.getPosition().x + 25.f,
    weatherPanel.getPosition().y + 35.f
});

music.setPosition({
    musicPanel.getPosition().x + 25.f,
    musicPanel.getPosition().y +35.f
});

status.setPosition({
    80.f,
    800.f
});

settingsMenu.setPosition({
    700.f,
    450.f
});

navHome.setPosition({
    80.f,
    300.f
});

navMusic.setPosition({
    80.f,
    390.f
});

navSettings.setPosition({
    80.f,
    480.f
});

sf::Text glow = sat;
glow.setFillColor(sf::Color(255, 255, 255, 40));
glow.setPosition(sat.getPosition() + sf::Vector2f(-3.f, -3.f));

        prozor.clear(pozadina);

        switch (trenutniEkran)
        {
            case Ekran::Home:
                prozor.draw(sat);
                prozor.draw(datum);
                prozor.draw(status);
                prozor.draw(weatherPanel);
                prozor.draw(weatherTitle);
                prozor.draw(weatherTemp);
                prozor.draw(weatherInfo);
                prozor.draw(musicPanel);
                prozor.draw(musicTitle);
                prozor.draw(albumCover);
                prozor.draw(songtitle);      
                prozor.draw(artist);
                prozor.draw(controls);
                prozor.draw(headerDivider);
                break;

            case Ekran::Music:
                drawMusicScreen(prozor, music, panel);
                break;

            case Ekran::Settings:
                drawSettingsScreen(prozor, panel, naslov);
                prozor.draw(settingsMenu);
                break;
        }

        prozor.draw(sidebarline);
        prozor.draw(navIndicator);
        prozor.draw(sidebarInfoDivider);

        prozor.draw(navHome);
        prozor.draw(navMusic);
        prozor.draw(navSettings);
        


       for(size_t i = 0; i < notifications.size();i++){
        const auto& n = notifications[i];
        float alpha = 255.f;

        if(n.timer < 1.f){
            alpha = n.timer * 255.f;
        }

        sf::RectangleShape box({400.f, 50.f});

        box.setPosition({
            30.f,
            n.y + i * 60.f
        });
        box.setFillColor(
            sf::Color(
                30,
                30,
                30,
                static_cast<std::uint8_t>(alpha * 0.8f)
            )
        );

        box.setOutlineThickness(1.f);

        box.setOutlineColor(
            sf::Color(
                255,
                255,
                255,
                static_cast<std::uint8_t>(alpha)
            )
        );

        sf::Text t(font);
        t.setCharacterSize(24);
        t.setString(n.text);

        t.setFillColor(
            sf::Color(
                255,
                255,
                255,
                static_cast<std::uint8_t>(alpha)
            )
        );

        t.setPosition({
            50.f,
            n.y + i *60.f +10.f
        });
        
        prozor.draw(box);
        prozor.draw(t);
        
       }
       prozor.draw(versionText);

        prozor.display();
    }

    return 0;
}