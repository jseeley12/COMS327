/*
* JOSHUA SEELEY
*/

#include <iostream>
#include <vector>
#include <algorithm>
#include <ctime>
#include <cstdlib>

using namespace std;

const int START_POINTS = 100;
const int MAX_BET = 100;
int countOfSplit = 0;
int betForSplit = 0;

// Card structure
struct Card {
    enum Rank { ACE = 1, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE, TEN, JACK, QUEEN, KING };
    enum Suit { HEARTS, DIAMONDS, CLUBS, SPADES };

    Rank rank;
    Suit suit;
};

class Deck {
private:
    vector<Card> cards;

public:
    Deck() {
        for (int s = Card::HEARTS; s <= Card::SPADES; ++s) {
            for (int r = Card::ACE; r <= Card::KING; ++r) {
                cards.push_back({ static_cast<Card::Rank>(r), static_cast<Card::Suit>(s) });
            }
        }
    }

    void shuffle() {
        random_shuffle(cards.begin(), cards.end());
    }

    Card dealCard() {
        Card card = cards.back();
        cards.pop_back();
        return card;
    }
};

class Player {
public:
    vector<Card> hand;
    int bet;

    static int points; 

    Player() : bet(0) {}

    void addCard(const Card& card) {
        hand.push_back(card);
    }

    int getTotal() const {
        int total = 0;
        int numAces = 0;

        for (const auto& card : hand) {
            if (card.rank >= Card::TEN) {
                total += 10;
            } else if (card.rank == Card::ACE) {
                ++numAces;
                total += 1; 
            } else {
                total += card.rank;
            }
        }

        // Adjust total for Aces
        while (numAces > 0 && total <= 11) {
            total += 10; 
            --numAces;
        }

        return total;
    }

   void displayHand(bool showSecondCard = true) const {
    for (size_t i = 0; i < hand.size(); ++i) {
        cout << "┌─────────┐ ";
    }
    cout << endl;

    for (size_t i = 0; i < hand.size(); ++i) {
        if (i == 1 && !showSecondCard) {
            cout << "│░░░░░░░░░│ ";
        } else {
            string rankStr = getRankString(hand[i].rank);
            string padding((8 - rankStr.size()), ' ');
            if (hand[i].rank == Card::TEN) {
                padding = string((8 - rankStr.size()), ' '); 
            }
            cout << "│" << rankStr << padding << " │ ";
        }
    }
    cout << endl;

    cout << "│         │ ";
    for (size_t i = 1; i < hand.size(); ++i) {
        if (i == 1 && !showSecondCard) {
            cout << "│░░░░░░░░░│ ";
        } else {
            cout << "│         │ ";
        }
    }
    cout << endl;

    cout << "│         │ ";
    for (size_t i = 1; i < hand.size(); ++i) {
        if (i == 1 && !showSecondCard) {
            cout << "│░░░░░░░░░│ ";
        } else {
            cout << "│         │ ";
        }
    }
    cout << endl;

    for (size_t i = 0; i < hand.size(); ++i) {
        if (i == 1 && !showSecondCard) {
            cout << "│░░░░░░░░░│ ";
        } else {
            cout << "│         │ ";
        }
    }
    cout << endl;

    for (size_t i = 0; i < hand.size(); ++i) {
        if (i == 1 && !showSecondCard) {
            cout << "│░░░░░░░░░│ ";
        } else {
            cout << "│    " << getSuitSymbol(hand[i].suit) << "    │ ";
        }
    }
    cout << endl;

    for (size_t i = 0; i < hand.size(); ++i) {
        if (i == 1 && !showSecondCard) {
            cout << "│░░░░░░░░░│ ";
        } else {
            cout << "│         │ ";
        }
    }
    cout << endl;

    cout << "│         │ ";
    for (size_t i = 1; i < hand.size(); ++i) {
        if (i == 1 && !showSecondCard) {
            cout << "│░░░░░░░░░│ ";
        } else {
            cout << "│         │ ";
        }
    }
    cout << endl;

    for (size_t i = 0; i < hand.size(); ++i) {
        if (i == 1 && !showSecondCard) {
            cout << "│░░░░░░░░░│ ";
        } else {
            string rankStr = getRankString(hand[i].rank);
            string padding((8 - rankStr.size()), ' '); 
            if (hand[i].rank == Card::TEN) {
                padding = string((8 - rankStr.size()), ' '); 
            }
            cout << "│" << padding << rankStr << " │ ";
        }
    }
    cout << endl;

    for (size_t i = 0; i < hand.size(); ++i) {
        cout << "└─────────┘ ";
    }
    cout << endl;

  if (showSecondCard || hand.size() < 2) {
    cout << "Total: " << getTotal() << endl;
} else {
    cout << "Total: ";
    if(hand[0].rank == Card::JACK || hand[0].rank == Card::QUEEN || hand[0].rank == Card::KING){
        cout << "10" << endl;
    } else {
        cout << static_cast<int>(hand[0].rank) << endl;
    }
}
   }


    void placeBet() {
        cout << "You have " << points << " points. Place your bet (up to " << min(points, MAX_BET) << " points): ";
        cin >> bet;
        while (bet < 0 || bet > min(points, MAX_BET)) {
            cout << "Invalid bet. Please enter a bet between 0 and " << min(points, MAX_BET) << ": ";
            cin >> bet;
        }
    }
//Can double down
    bool canDoubleBet() const {
        return (bet * 2) <= points;
    }
//Double down
    void doubleBet() { 
        bet *= 2; 
    }
    
    

protected:
    string getRankString(Card::Rank rank) const {
        switch (rank) {
            case Card::ACE:   return "A";
            case Card::TWO:   return "2";
            case Card::THREE: return "3";
            case Card::FOUR:  return "4";
            case Card::FIVE:  return "5";
            case Card::SIX:   return "6";
            case Card::SEVEN: return "7";
            case Card::EIGHT: return "8";
            case Card::NINE:  return "9";
            case Card::TEN:   return "10";
            case Card::JACK:  return "J";
            case Card::QUEEN: return "Q";
            case Card::KING:  return "K";
            default:          return "U";
        }
    }

    string getSuitSymbol(Card::Suit suit) const {
        switch (suit) {
            case Card::HEARTS:   return "♥";
            case Card::DIAMONDS: return "♦";
            case Card::CLUBS:    return "♣";
            case Card::SPADES:   return "♠";
            default:             return "U";
        }
    }
};


int Player::points = START_POINTS;

// Dealer class
class Dealer : public Player {
public:
    void showFirstCard() const {
        displayHand(false);
    }

    bool shouldHit() const {
        return getTotal() < 17; 
    }
 
};
void playHand(Player& player, Deck& deck) {
    
    while (player.getTotal() < 21 && player.getTotal() < 21) {
        
        char choice;
        cout << "Do you want to hit (h) or stand (s)";
        cin >> choice;

        if (choice == 'h') {
            player.addCard(deck.dealCard());
            cout << "Your hand:" << endl;
            player.displayHand();
        } else if (choice == 's') {
            break;
        } else {
            cout << "Invalid choice. Please enter 'h' to hit, 's' to stand" << endl;
        }
    }
    if(player.getTotal() == 21){
            cout << "You have Blackjack! Congratulations!" << endl;
             
    }
    if(player.getTotal() > 21){
        cout << "Bust!" << endl;
    }
  
    countOfSplit++;
}
void determineWinner(Player& player, Dealer& dealer) {
    int playerTotal = player.getTotal();
    int dealerTotal = dealer.getTotal();

    if (playerTotal > 21) {
        cout << "Bust! You lose." << endl;
        Player::points -= player.bet; 
    } else if (dealerTotal > 21 || playerTotal > dealerTotal) {
        cout << "You win!" << endl;
        Player::points += player.bet;
    } else if (playerTotal < dealerTotal) {
        cout << "You lose." << endl;
        Player::points -= player.bet;
    } else {
        cout << "Push (tie)." << endl;
    }
}

// Function to play the game
void playGame() {
    cout << "Welcome to Blackjack!\n";
char choice;
    Player newPlayer;
    Deck deck;
    deck.shuffle();
    char yesno;
    Player player;
    Dealer dealer;

    
    player.placeBet();

    // Deal initial hands
    player.addCard(deck.dealCard());
    dealer.addCard(deck.dealCard());
    player.addCard(deck.dealCard());
    dealer.addCard(deck.dealCard());

    cout << "Your hand:" << endl;
    player.displayHand();
    cout << "Dealer's hand:" << endl;
    dealer.showFirstCard();

    // Check for player blackjack
    if (player.getTotal() == 21 && dealer.getTotal() != 21) {
        cout << "You have Blackjack! Congratulations!" << endl;
        Player::points += (player.bet * 2.5); 
        Player::points -= player.bet;
        cout << "Your points: " << Player::points << endl;
        return; 
    }

    // Check for dealer blackjack
    if (dealer.getTotal() == 21 && dealer.hand[0].rank != Card::ACE) {
        cout << "Dealer has Blackjack!" << endl;
        dealer.displayHand();
        player.points -= player.bet;
        cout << "Your points: " << Player::points << endl;
       
        return; 
    }

    // Check for both having blackjack
    if (player.getTotal() == 21 && dealer.getTotal() == 21) {
        cout << "It's a push! Both you and the dealer have Blackjack." << endl;
        cout << "Your points: " << Player::points << endl;
        return; 
    }

    // Check if the dealer's face-up card is an Ace
    if (dealer.hand[0].rank == Card::ACE) {
        cout << "The dealer's face-up card is an Ace. Would you like insurance? (y/n)";
        cin >> yesno;
        if (yesno == 'y') {
           
            Player::points -= (player.bet / 2);
            cout << "You bought insurance. Half of your bet is deducted." << endl;

            // Check if the dealer has blackjack
            if (dealer.getTotal() == 21) {
                cout << "The dealer has blackjack. Insurance pays 2 to 1." << endl;
                Player::points += player.bet; 
            } else {
                cout << "The dealer does not have blackjack. The round continues." << endl;
            }
        }
    }
    // Player's turn
   // bool split = false; 
    while (player.getTotal() < 21 && countOfSplit != 2) {
        cout << "Do you want to hit (h), stand (s), split (p) or double down (d)? ";
        cin >> choice;

        if (choice == 'h') {
            player.addCard(deck.dealCard());
            cout << "Your hand:" << endl;
            player.displayHand();
            } else if (choice == 's') {
            break;
        }else if(choice == 'p' && player.hand.size() == 2 && player.canDoubleBet()){
            if((player.hand[0].rank == 10 && player.hand[1].rank == 11) || 
            (player.hand[0].rank == 10 && player.hand[1].rank == 12) ||
            (player.hand[0].rank == 10 && player.hand[1].rank == 13) ||
            (player.hand[0].rank == 11 && player.hand[1].rank == 10) || 
            (player.hand[0].rank == 11 && player.hand[1].rank == 12) ||
            (player.hand[0].rank == 11 && player.hand[1].rank == 13) || 
            (player.hand[0].rank == 12 && player.hand[1].rank == 10) || 
            (player.hand[0].rank == 12 && player.hand[1].rank == 11) ||
            (player.hand[0].rank == 12 && player.hand[1].rank == 13) ||
            (player.hand[0].rank == 13 && player.hand[1].rank == 10) || 
            (player.hand[0].rank == 13 && player.hand[1].rank == 11) ||
            (player.hand[0].rank == 13 && player.hand[1].rank == 12) ||
            (player.hand[0].rank == 11 && player.hand[1].rank == 10) || 
            (player.hand[0].rank == 12 && player.hand[1].rank == 10) ||
            (player.hand[0].rank == 13 && player.hand[1].rank == 10) ||
            (player.hand[0].rank == 10 && player.hand[1].rank == 11) || 
            (player.hand[0].rank == 12 && player.hand[1].rank == 11) ||
            (player.hand[0].rank == 13 && player.hand[1].rank == 11) ||
            (player.hand[0].rank == 10 && player.hand[1].rank == 12) || 
            (player.hand[0].rank == 11 && player.hand[1].rank == 12) ||
            (player.hand[0].rank == 13 && player.hand[1].rank == 12) ||
            (player.hand[0].rank == 10 && player.hand[1].rank == 13) || 
            (player.hand[0].rank == 11 && player.hand[1].rank == 13) ||
            (player.hand[0].rank == 12 && player.hand[1].rank == 13) ||(player.hand[0].rank == player.hand[1].rank)){
                   
                
                newPlayer.bet = player.bet;
                 newPlayer.addCard(player.hand[1]); 
                newPlayer.addCard(deck.dealCard()); 
                player.hand.pop_back();
                player.addCard(deck.dealCard());
                // Play the first hand
                cout << "First hand:" << endl;
                player.displayHand();
                playHand(player, deck);
              // Play the Second hand
                cout << "Second hand:" << endl;
                newPlayer.displayHand();
                 playHand(newPlayer, deck);
                 


            }else{
                cout<<"Invalid. You can only split the cards of the same rank";
            }
        
        } else if (choice == 'd' && player.hand.size() == 2 && player.canDoubleBet()) {
            player.doubleBet();
            player.addCard(deck.dealCard());
            cout << "Your hand:" << endl;
            player.displayHand();
            if(player.getTotal() > 21){
             break;
            }
            break;
        } else {
            cout << "Invalid choice. Please enter 'h' to hit, please enter 'p' to split,'s' to stand, or 'd' to double down." << endl;
        }
    }


    // Dealer's turn
    while (dealer.shouldHit()) {
        dealer.addCard(deck.dealCard());
    }

    // Display dealer's hand
    cout << "Dealer's hand:" << endl;
    dealer.displayHand();

   determineWinner(player, dealer);
   if(choice == 'p'){
   determineWinner(newPlayer, dealer);
   }
countOfSplit = 0;

    cout << "Your points: " << Player::points << endl;

    if (Player::points <= 0) {
        cout << "You've run out of points. Game over!" << endl;
        exit(0); // End the game if the player runs out of points
    }
}


int main() {
    srand(static_cast<unsigned int>(time(nullptr))); 
    char playAgain;
    if(Player::points <= 0){
        return 0;
    }

    do {
        playGame();
        cout << "Do you want to play again? (y/n) ";
        cin >> playAgain;
    } while (playAgain == 'y');

    return 0;
}
