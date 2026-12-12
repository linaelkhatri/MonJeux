#pragma once
#include <SFML/Graphics.hpp>
#include <string>

// Texte UTF-8 -> texte SFML (pour les accents)
inline sf::String utf8(const std::string& s) {
    return sf::String::fromUtf8(s.begin(), s.end());
}

// Un rectangle cliquable avec un libelle.
class Bouton {
public:
    Bouton(sf::Vector2f position, sf::Vector2f taille, std::string libelle)
        : zone_(position, taille), libelle_(std::move(libelle)) {}

    bool contient(sf::Vector2f point) const { return zone_.contains(point); }
    sf::Vector2f position() const { return zone_.position; }
    sf::Vector2f taille() const { return zone_.size; }

    void dessiner(sf::RenderWindow& fenetre, const sf::Font& police, bool actif = true) const {
        sf::RectangleShape fond(zone_.size);
        fond.setPosition(zone_.position);
        fond.setFillColor(actif ? sf::Color(28, 92, 130) : sf::Color(110, 110, 110));
        fenetre.draw(fond);

        sf::Text texte(police, utf8(libelle_), 20);
        texte.setFillColor(sf::Color::White);
        const sf::FloatRect t = texte.getLocalBounds();
        texte.setOrigin({t.position.x + t.size.x / 2.f, t.position.y + t.size.y / 2.f});
        texte.setPosition({zone_.position.x + zone_.size.x / 2.f,
                           zone_.position.y + zone_.size.y / 2.f});
        fenetre.draw(texte);
    }
private:
    sf::FloatRect zone_;
    std::string libelle_;
};
