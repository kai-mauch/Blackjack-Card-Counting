#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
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
    int currentIndex = 0;
    int true_count = 0;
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

    Card deal() {
        Card dealt_card = cards[currentIndex++];
        true_count += dealt_card.hi_lo_value;
        return dealt_card;
    }

    int get_true_count() {
        return true_count;
    }

    int cardsRemaining() {
        return cards.size() - currentIndex;
    }

    void shuffle() {
        // get a random seed from the hardware (ensures different shuffle every time)
        random_device rd;

        // create a high quality random number generator seeded with the hardware random number
        mt19937 rng(rd());

        // randomly rearrange all cards in the vector from first to last
        std::shuffle(cards.begin(), cards.end(), rng);

        currentIndex = 0;
    }
};

class Hand {
public:
    vector<Card> cards; // Player's

    void addCard(Card c) {
        cards.push_back(c);
    }

    int getTotal() {
        int total = 0;
        int aces = 0;
        for (Card c : cards) {
            if (c.rank == "A") { //initially treat every ace as 11
                total += 11;
                aces += 1;
            }
            else if (c.rank == "J" || c.rank == "Q" || c.rank == "K") {
                total += 10;
            }
            else {
                total += stoi(c.rank);
            }
        }

        while (total > 21 && aces > 0) {
            total -= 10;
            aces --;
        }
        return total;
    }

    bool isBust() {
        return getTotal() > 21;
    }

    bool isBlackjack() {
        return cards.size() == 2 && getTotal() == 21;
    }

    void display(bool hideLast = false) {
        for (int i = 0; i < cards.size(); i++) {
            // hide the last card instead of the first
            if (i == cards.size() - 1 && hideLast)
                cout << "[ Hidden ]" << endl;
            else
                cout << cards[i].rank << " of " << cards[i].suit << endl;
        }
        if (!hideLast)
            cout << "Total: " << getTotal() << endl;
    }
};

int main() {
    Deck deck;
    deck.shuffle();

    Hand playerhand;
    Hand dealerhand;

    playerhand.addCard(deck.deal());
    dealerhand.addCard(deck.deal());
    playerhand.addCard(deck.deal());
    dealerhand.addCard(deck.deal());

    cout << "Dealer shows: " << endl;
    dealerhand.display(true);
    cout << "Player has: " << endl;
    playerhand.display();
    cout << "Running Count: " << deck.get_true_count() << endl;

    //player's turn
    while (!playerhand.isBust()) {
        cout << "Hit or Stand?" << endl;
        string choice;
        cin >> choice;

        if (choice == "Hit") {
            playerhand.addCard(deck.deal());
            playerhand.display();
            cout << "Running Count: " << deck.get_true_count() << endl;
        }

        else {
            break; // player chooses to stand
        }
    }

    cout << "Dealer has: " << endl;
    dealerhand.display();

    while (dealerhand.getTotal() < 17) {
        cout << "Dealer hits" << endl;
        dealerhand.addCard(deck.deal());
        dealerhand.display();
    }

    //determine winner
    int playertotal = playerhand.getTotal();
    int dealertotal = dealerhand.getTotal();


    cout << "\nPlayer: " << playertotal << endl;
    cout << "Dealer: " << dealertotal << endl;

    if (playerhand.isBust())
        cout << "You bust! Dealer wins." << endl;
    else if (dealerhand.isBust())
        cout << "Dealer busts! You win." << endl;
    else if (playertotal > dealertotal)
        cout << "You win!" << endl;
    else if (playertotal < dealertotal)
        cout << "Dealer wins." << endl;
    else
        cout << "Push!" << endl;

    cout << "\nRunning count: " << deck.get_true_count() << endl;
    cout << "Cards remaining: " << deck.cardsRemaining() << endl;
}



