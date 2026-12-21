// Homework 17, problem 4 -- solution: A deck of cards.
//
// Compile: g++ -std=c++20 -Wall -Wextra -pedantic -o cards exercises/17/homework/solutions/04-cards.cpp
// Run:     ./cards

#include <algorithm>
#include <iostream>
#include <random>
#include <ranges>
#include <string>
#include <vector>

enum class Suit { clubs, diamonds, hearts, spades };

struct Card {
    Suit suit = Suit::clubs;
    int rank = 1;
};

std::string to_string(Suit suit) {
    switch (suit) {
    case Suit::clubs:
        return "clubs";
    case Suit::diamonds:
        return "diamonds";
    case Suit::hearts:
        return "hearts";
    case Suit::spades:
        return "spades";
    }
    return "unknown";
}

std::string to_string(const Card& card) {
    std::string rank;
    switch (card.rank) {
    case 1:
        rank = "ace";
        break;
    case 11:
        rank = "jack";
        break;
    case 12:
        rank = "queen";
        break;
    case 13:
        rank = "king";
        break;
    default:
        rank = std::to_string(card.rank);
        break;
    }
    return rank + " of " + to_string(card.suit);
}

std::vector<Card> make_deck() {
    std::vector<Card> deck;
    for (Suit suit : {Suit::clubs, Suit::diamonds, Suit::hearts, Suit::spades}) {
        for (int rank = 1; rank <= 13; ++rank) {
            deck.push_back({suit, rank});
        }
    }
    return deck;
}

int main() {
    std::vector<Card> deck = make_deck();
    std::random_device device;
    std::mt19937 generator(device());
    std::ranges::shuffle(deck, generator);

    for (const Card& card : deck | std::views::take(5)) {
        std::cout << to_string(card) << "\n";
    }
    return 0;
}
