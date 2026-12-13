#include "Random.h"
#include <algorithm>
#include <cassert>
#include <iostream>

struct Card {
  enum Rank {
    ace,
    two,
    three,
    four,
    five,
    six,
    seven,
    eight,
    nine,
    ten,
    jack,
    queen,
    king,
    max_ranks,
  };
  enum Suit { club, diamond, heart, spade, max_suits };

  static constexpr std::array<Rank, max_ranks> allRanks{
      ace,   two,  three, four, five,  six, seven,
      eight, nine, ten,   jack, queen, king};
  static constexpr std::array<Suit, max_suits> allSuits{club, diamond, heart,
                                                        spade};

  int getValue() {
    static constexpr std::array rankValues{11, 2, 3,  4,  5,  6, 7,
                                           8,  9, 10, 10, 10, 10};
    return rankValues[rank];
  }

  friend std::ostream &operator<<(std::ostream &out, const Card &card) {
    static constexpr std::array<char, max_ranks> rankCode{
        'A', '2', '3', '4', '5', '6', '7', '8', '9', 'T', 'J', 'Q', 'K'};
    static constexpr std::array<char, max_ranks> suitCode{'C', 'D', 'H', 'S'};
    out << rankCode[card.rank] << suitCode[card.suit];
    return out;
  }

  Rank rank{};
  Suit suit{};
};

class Deck {
public:
  Deck() : m_cards{}, m_top{0} {
    std::size_t counter = 0;
    for (auto suit : Card::allSuits) {
      for (auto rank : Card::allRanks) {
        m_cards[counter++] = Card{rank, suit};
      }
    }
  }

  Card dealCard() {
    assert(m_top < 52 && "Deck::dealCard has ran out of cards");
    return m_cards[m_top++];
  };

  void shuffle() {
    std::shuffle(m_cards.begin(), m_cards.end(), Random::mt);
    m_top = 0;
  }

private:
  std::array<Card, 52> m_cards{};
  std::size_t m_top{}; // next card
};

struct Player {
  int score{};
};

namespace Settings {
int limit{21};
int stop{17};
} // namespace Settings

bool playBlackJack() {
  Deck deck{};
  deck.shuffle();
  int dealer{deck.dealCard().getValue()};
  std::cout << "The dealer is showing: " << dealer << '\n';
  int player{deck.dealCard().getValue() + deck.dealCard().getValue()};
  std::cout << "You are showing: " << player << '\n';
  // player's turn
  while (true) {
    std::cout << "(h) to hit, or (s) to stand: ";
    char input{};
    std::cin >> input;
    if (input == 's')
      break;
    if (input == 'h') {
      Card card = deck.dealCard();
      player += card.getValue();
      std::cout << "You were dealt " << card << ". You now have: " << player
                << '\n';
      if (player > Settings::limit) {
        std::cout << "You went bust!\n";
        return false;
      }
    } else {
      std::cout << "Invalid input.\n";
    }
  }
  // dealer's turn
  while (dealer < Settings::stop) {
    Card card = deck.dealCard();
    dealer += card.getValue();
    std::cout << "The dealer flips a " << card << ". They now have: " << dealer
              << '\n';
  }
  if (dealer > Settings::limit) {
    std::cout << "The dealer went bust!\n";
    return true;
  }
  return player > dealer;
}

int main() {
  if (!playBlackJack()) {
    std::cout << "You lose!\n";
  } else {
    std::cout << "You win!\n";
  }
  return 0;
}
