#include <iostream>
#include <unordered_map>
#include <string>
#include <fstream>
#define LOG(x) std::cout << x << "\n";


std::unordered_map<int, std::string> inventory;

void loadFile() {
  std::ifstream inFile("pos.txt");
  int PO;
  std::string date;


  if (inFile.is_open()) {
    while(inFile >> PO >> date) {
      inventory[PO] = date;
    }
  } else {
    std::cerr << "Unable to Load file P" << "\n";
  }
  inFile.close();
}

void writeFile() {
  std::ofstream outputFile("pos.txt");
  int PO;
  std::string date;

  if(outputFile.is_open()) {
    for(const auto& [PO, date] : inventory) {
      outputFile << PO << " " << date << "\n";
    }
    outputFile.close();
    LOG("File written succesfully!");
  } else {
    std::cerr << "Failed to write to file!" << "\n";
  }
}
void addPO(int PO, std::string date) {
  inventory[PO] = date;
  std::cout << "Added: " << PO << " On " << date << "\n";
  std::cout << "\n";
  writeFile();
}

void listPO() {
  for (const auto& [PO, date] : inventory) {
    std::cout << "PO: " << PO << " Came in on: " << date << "\n";
    std::cout << "\n";
  }
}

void searchPO(int PO) {
  if (inventory.contains(PO)) {
    std::cout << " Came in on: " << inventory.at(PO) << "\n";
    std::cout << "\n";
  } else {
    std::cout << "PO: " << PO << " Not in yet!" << "\n";
    std::cout << "\n";
  }
}

void deletePO(int PO) {
  char choice;
  std::cout << "Are you sure you want to delete " << PO << "? Press Y or N" << "\n";
  std::cin >> choice;
  std::cout << "\n";
  if (std::tolower(choice) == 'y') {
    inventory.erase(PO);
    std::cout << "PO: " << PO << " Deleted.";
    std::cout << "\n";
    writeFile();
  } else {
    std::cout << "PO: " << PO << " Not deleted.";
    std::cout << "\n";
  }
}

void printMenu() {
  int input;
  int PO;
  std::string date;


  std::cout << "Main Menu" << "\n" << "Please choose an option below" << "\n";
  std::cout << "\n";
  std::cout << "1: Add new PO #" << "\n";
  std::cout << "2: List All PO #'s" << "\n";
  std::cout << "3: Search for PO #" << "\n";
  std::cout << "4: Delete PO #" << "\n";
  std::cout << "\n";

  std::cin >> input;
  std::cout << "\n";

  switch (input) {
    
    case 1:
      std::cout << "Please enter PO #" << "\n";
      std::cout << "\n";
      std::cin >> PO;
      std::cout << "\n";
      std::cout << "Please enter date" << "\n";
      std::cout << "\n";
      std::cin >> date;
      std::cout << "\n";
      addPO(PO, date);
      std::cout << "\n";
      printMenu();
      break;

    case 2:
      listPO();
      std::cout << "\n";
      printMenu();
      break;

    case 3:
      std::cout << "Please enter PO #" << "\n";
      std::cout << "\n";
      std::cin >> PO;
      std::cout << "\n";
      searchPO(PO);
      std::cout << "\n";
      printMenu();
      break;

    case 4:
      std::cout << "Please enter PO #" << "\n";
      std::cout << "\n";
      std::cin >> PO;
      std::cout << "\n";
      deletePO(PO);
      std::cout << "\n";
      printMenu();
      break;

    default:
      std::cout << "Invalid choice please try again." << "\n";
      std::cout << "\n";
      printMenu();
      break;
  }
}


int main (int argc, char *argv[]) {
  loadFile();
  printMenu();
  return 0;
}
