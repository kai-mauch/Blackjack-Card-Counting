#include <iostream>
#include <string>
#include <vector>
using namespace std;

class Card {
public:
    string suit;
    string rank;
    int blackjack_value; // 1-11
    int hi_lo_value; // +1, -1, 0

    Card(string rank, string suit, int hi_lo_value) {
        this->rank = rank;
        this->suit = suit;
        this->hi_lo_value = hi_lo_value;
    }

    void display() {
        cout << rank << " of " << suit << endl;
    }
};


class Deck{
public:
    vector<Card> cards;

    Deck() {
        vector<string> suits = {"Hearts", "Diamonds", "Clubs", "Spades"};
        vector<string> ranks = {"2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K", "A"};

        for (string suit: suits) {
            for (string rank: ranks) {
                int hi_lo;
                if (rank == "2" || rank == "3" || rank == "4" || rank == "5" || rank == "6") {
                    hi_lo = 1;
                }
                else if (rank == "7" || rank == "8" || rank == "9") {
                    hi_lo = 0;
                }
                else if (rank == "10" || rank == "J" || rank == "Q" || rank == "K" || rank == "A") {
                    hi_lo = -1;
                }

                cards.push_back(Card(rank, suit, hi_lo));
            }
        }
    }
};
int main() {
    Deck deck;
    cout << deck.cards.size() << endl;

}


