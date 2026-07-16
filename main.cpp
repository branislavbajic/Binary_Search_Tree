#include <iostream>
#include <memory>

#include "bst.h"

int main() {

    std::unique_ptr<BST> bst = std::make_unique<BST>();

    bool finished = false;
    int choice, value;
    std::string name;


    while (!finished) {
        system("cls");
        std::cout << "\tStablo binarnog pretrazivanja" << std::endl;
        std::cout << "\n1 - Uvoz stabla" << std::endl;
        std::cout << "2 - Dodavanje elementa" << std::endl;
        std::cout << "3 - Brisane elementa" << std::endl;
        std::cout << "4 - Pretraga" << std::endl;
        std::cout << "5 - Minimalna i maksmimalna vrednost" << std::endl;
        std::cout << "6 - Ispis stabla" << std::endl;
        std::cout << "0 - Kraj rada" << std::endl;

        std::cout << "\nIzbor: ";
        std::cin >> choice;

        try {
            switch (choice) {

                case 1:
                    system("cls");

                    if (bst->getNumberOfElements() != 0) {
                        std::cout << "Cvorovi se mogu uvesti samo kada je stablo prazno!\n" << std::endl;
                    }
                    else {
                        std::cout << "Naziv fajla sa stablom: ";
                        std::cin >> name;

                        bst->restoreFromFile(name);

                        std::cout << "Stablo je uspesno uvezeno.\n" << std::endl;
                    }

                    system("pause");
                    break;

                case 2:
                    system("cls");

                    system("pause");
                    break;

                case 4:
                    system("cls");

                    std::cout << "Vrednost elementa: ";
                    std::cin >> value;

                    if (bst->search(value)) {
                        std::cout << "\nVrednost postoji u stablu." << std::endl;
                    }
                    else {
                        std::cout << "\nVrednost nije nadjena u stablu" << std::endl;
                    }

                    system("pause");
                    break;

                case 5:
                    system("cls");

                    bst->findMinMax();

                    system("pause");
                    break;

                case 6:
                    system("cls");

                    bst->printLevelOrder();

                    system("pause");
                    break;

                case 0:
                    system("cls");
                    finished = true;
                    std::cout << "Hvala na koriscenju!" << std::endl;
                    break;

                default:
                    system("cls");
                    std::cout << "Nepostojeca opcija!" << std::endl;
                    system("pause");
                    break;
            }
        }
        catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            system("pause");
        }

    }

    return 0;
}