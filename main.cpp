#include <SFML/Graphics.hpp>
#include <iostream>

struct Ball{
    sf::CircleShape shape;
    sf::Vector2f velocity{0.f, 0.f};
    
    Ball(float radius, sf::Vector2f startPos){
        shape.setRadius(radius);
        shape.setOrigin(sf::Vector2f(radius, radius));
        shape.setPosition(startPos);
        shape.setFillColor(sf::Color::Blue);
    }
    
    void update(float dt){
        const float gravity = 981.f;
        velocity.y += gravity * dt;
        shape.move(velocity * dt);
    }
        
};

struct Border {
    sf::RectangleShape border;
    
    Border(sf::Vector2f size, sf::Vector2f windowSize) {
        border.setSize(size);
        border.setOrigin(size * 0.5f);
        border.setPosition(windowSize * 0.5f);
        border.setOutlineColor(sf::Color::Green);
        border.setOutlineThickness(1.f);
        border.setFillColor(sf::Color::Black);
    }
};


int main(){

    const int HEIGHT = 800;
    const int WIDTH = 600;
    
    sf::RenderWindow window(sf::VideoMode({HEIGHT, WIDTH}), "Rocket");
    sf:: Clock clock;
    
    // Ball Settings
    Ball ball(20.f, sf::Vector2f(400.f, 100.f));
    
    // Border/Rectangle Settings
    Border rectangle(sf::Vector2f(HEIGHT - 100, WIDTH - 100), sf::Vector2f(HEIGHT, WIDTH));
    
    while (window.isOpen()){
        while (const std::optional event = window.pollEvent()){
            if (event->is<sf::Event::Closed>()){
                window.close();
            }
        }
        
        // Collision with floor physics
        sf::Vector2f ballPos= ball.shape.getPosition();
        if (ballPos.y > 510 + ball.shape.getRadius()){
            ball.velocity.y *= -0.8f;
            ball.shape.setPosition({ballPos.x, 510 + ball.shape.getRadius()});
        }
        
        // Gravity acting with time
        float dt = clock.restart().asSeconds();
        ball.update(dt);
        
        
        window.clear();
        window.draw(rectangle.border);
        window.draw(ball.shape);
        window.display();
        
        
    }
}
