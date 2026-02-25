#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>
float mass1 = 1000, mass2 = 10, g = 2;

class gravitysource {
private:
    sf::Vector2f vec;
    float stren;
    sf::CircleShape S;
public:
    gravitysource(float pos_x, float pos_y, float stren) {
        this->stren = stren;
        vec = {pos_x, pos_y};
        S.setPosition(vec);
        S.setFillColor(sf::Color::White);
        S.setRadius(20.0f);
        S.setOrigin({20.0f, 20.0f});

    }

    void rend(sf::RenderWindow &win) {
        S.rotate(sf::degrees(1));
        win.draw(S);
    }

    sf::Vector2f get_position() const { return vec; }
    float get_stren() const { return stren; }
    float get_stren(){
        return stren;
    }

};

class object {
private:
    sf::Vector2f pos;
    sf::Vector2f velocity;
    sf::CircleShape o;
    float time = 1.0f / 60.0f;

public:
    object(float pos_x, float pos_y, float vel_x, float vel_y) {
        pos = {pos_x, pos_y};
        velocity = {vel_x, vel_y};
        o.setPosition(pos);
        o.setFillColor(sf::Color::Green);
        o.setRadius(3.0f);
        o.setOrigin({3.0f, 3.0f});
    }
void set_color(sf::Color col)
{
    o.setFillColor(col);
}

void update(const gravitysource &S) {
    float dis_x = S.get_position().x - pos.x;
    float dis_y = S.get_position().y - pos.y;
    float dis = sqrt(dis_x * dis_x + dis_y * dis_y);
    float invDist3 = 1.0f / dis;
    float  norm_x = invDist3*dis_x;
    float norm_y = invDist3*dis_y;
    float dropoff=invDist3*invDist3;


    float a_x = norm_x * S.get_stren() *dropoff;
    float a_y = norm_y * S.get_stren() * dropoff;

    float dt = 1.0f / 60.0f;
    velocity.x += a_x ;
    velocity.y += a_y ;
    pos.x+=velocity.x ;
    pos.y+=velocity.y;
}


    void rend(sf::RenderWindow &win) {
        o.setPosition(pos);
          win.draw(o);
    }

};
sf::Color map_val(float value)
{
    if (value<0.)value=0.;
    if (value>1)value=1;
    int r=0,g=0,b=0;
    if(value<0.5){
        b=255*(1.-2*value);
        g=255*2*value;
    }else{
        g=255*(2.-2*value);
        r=255*(2*value-1);
    }
    return sf::Color(r,g,b);
}

int main() {
    unsigned width = 1600;
    unsigned height = 1000;

    std::vector<gravitysource> sources ;
    sources.push_back(gravitysource(500,500,7000));
    sources.push_back(gravitysource(1200,500,7000));


    int nums=10000;
    std::vector<object>objects;
    for (int i=0;i<nums;i++){
        objects.push_back(object(600,700,4,0.2+(0.1/nums)*i));
        float val =(float)i / (float)nums;
        sf::Color col = map_val(val);
        objects[i].set_color(col);
    }




    sf::RenderWindow window(sf::VideoMode({width, height}), "Gravity Simulation");
    window.setFramerateLimit(60);

    while (window.isOpen()) {
        while (auto event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();
            else if (const auto *KeyPressed = event->getIf<sf::Event::KeyPressed>())
                if (KeyPressed->scancode == sf::Keyboard::Scancode::Escape)
                    window.close();
        }

        window.clear();
        for(int i=0;i<sources.size();i++){
                for(int j=0;j<nums;j++){
                   objects[j].update(sources[i]);
              }
        }
        for(int i=0;i<sources.size();i++){
            sources[i].rend(window);
        }
        for(int i=0;i<objects.size();i++){
             objects[i].rend(window);
        }

        window.display();
    }

    return 0;
}



