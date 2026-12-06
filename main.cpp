#include <iostream>
#include <stdlib.h>

#include "BankData.h"
#include "FileManager.h"
#include "MenuModule.h"
#include "Utility.h"

int main()
{
    Utility::initializeConsole();
    Utility::clearScreen();

    BankData bank;
    FileManager::loadAll(bank);
    if (bank.skippedRecordCount > 0)
    {
        Utility::printWarning("Warning: " + String::fromInteger(bank.skippedRecordCount) + " damaged record(s) in the data files were skipped.");
    }
    if (!FileManager::saveAll(bank))
    {
        Utility::printWarning("Warning: data files could not be written. Check the folder permissions.");
    }

    MenuModule menuModule(bank);
    try
    {
        menuModule.run();
    }
    catch (const Utility::InputClosed &)
    {
        std::cout << "\nInput closed.\n";
    }

    FileManager::saveAll(bank);
    std::cout << "\n";
    Utility::printMargin(62);
    Utility::setColor(Utility::ConsoleColor::Green);
    std::cout << "Data saved successfully. Goodbye!\n\n";
    Utility::resetColor();
    return 0;
}
