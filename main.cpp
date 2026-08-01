#include <iostream>
#include <memory>

#include "bst.h"

void clearScreen() {
    std::cout << "\033[2J\033[1;1H";
}

void waitForInput() {
    std::cout << "\nPritisni Enter za nastavak...";
    std::cin.ignore();
    std::cin.get();
}

int main() {

    std::unique_ptr<BST> bst = std::make_unique<BST>();

    bool finished = false;
    int choice, value;
    std::string name;


    while (!finished) {
        clearScreen();
        std::cout << "\tStablo binarnog pretrazivanja" << std::endl;
        std::cout << "\n1 - Uvoz stabla" << std::endl;
        std::cout << "2 - Dodavanje elementa" << std::endl;
        std::cout << "3 - Brisane elementa" << std::endl;
        std::cout << "4 - Pretraga" << std::endl;
        std::cout << "5 - Minimalna i maksmimalna vrednost" << std::endl;
        std::cout << "6 - Pronalazak prethodnika i sledbenika" << std::endl;
        std::cout << "7 - Ispis stabla" << std::endl;
        std::cout << "0 - Kraj rada" << std::endl;

        std::cout << "\nIzbor: ";
        std::cin >> choice;

        try {
            switch (choice) {

                case 1:
                    clearScreen();

                    if (bst->getNumberOfElements() != 0) {
                        std::cout << "Cvorovi se mogu uvesti samo kada je stablo prazno!\n" << std::endl;
                    }
                    else {
                        std::cout << "Naziv fajla sa stablom: ";
                        std::cin >> name;

                        bst->restoreFromFile(name);

                        std::cout << "Stablo je uspesno uvezeno.\n" << std::endl;
                    }

                    waitForInput();
                    break;

                case 2:
                    clearScreen();

                    std::cout << "Vrednost elementa: ";
                    std::cin >> value;

                    bst->insert(value);

                    std::cout << "Element je uspesno dodat u stablo" << std::endl;

                    waitForInput();
                    break;

                case 3:
                    clearScreen();

                    std::cout << "Vrednost elementa: ";
                    std::cin >> value;

                    bst->deleteElement(value);

                    std::cout << "Element je uspesno uklonjen iz stabla" << std::endl;

                    waitForInput();
                    break;

                case 4:
                    clearScreen();

                    std::cout << "Vrednost elementa: ";
                    std::cin >> value;

                    if (bst->search(value) != bst->end()) {
                        std::cout << "\nVrednost postoji u stablu." << std::endl;
                    }
                    else {
                        std::cout << "\nVrednost nije nadjena u stablu" << std::endl;
                    }

                    waitForInput();
                    break;

                case 5:
                    clearScreen();

                    if (bst->getNumberOfElements() == 0) {
                        std::cout << "Stablo je prazno!" << std::endl;
                    }
                    else {
                        std::cout << "Minimalna vrednost: " << *bst->findMin() << std::endl;
                        std::cout << "Maksimalna vrednost: " << *bst->findMax() << std::endl;
                    }

                    waitForInput();
                    break;

                case 6:
                    clearScreen();

                    std::cout << "Vrednost elementa: ";
                    std::cin >> value;

                    if (auto it = bst->findPredecessor(value); it != bst->end()) {
                        std::cout << "Prethodnik: " << *it << std::endl;
                    }
                    else {
                        std::cout << "Prethodnik: Nema"; std::cout << std::endl;
                    }

                    if (auto it = bst->findSuccessor(value); it != bst->end()) {
                        std::cout << "Sledbenik: " << *it << std::endl;
                    }
                    else {
                        std::cout << "Sledbenik: Nema"; std::cout << std::endl;
                    }

                    waitForInput();
                    break;

                case 7:
                    clearScreen();

                    bst->printLevelOrder();

                    waitForInput();
                    break;

                case 0:
                    clearScreen();
                    finished = true;
                    std::cout << "Hvala na koriscenju!" << std::endl;
                    break;

                default:
                    clearScreen();
                    std::cout << "Nepostojeca opcija!" << std::endl;
                    waitForInput();
                    break;
            }
        }
        catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            waitForInput();
        }

    }

    return 0;
}