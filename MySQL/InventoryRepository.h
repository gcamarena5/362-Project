#pragma once
// Ethan: DIP abstraction

#include <string>
#include <vector>
#include "Item.h"

// Ethan: DIP (Dependency Inversion Principle)
// The menu side (Menu.h, MenuCommands.h, Database.cpp) only talks to this interface.
// MySqlInventoryRepository is the MySQL version that implements it.
// Nothing here mentions MySQL, so the menu side doesn't depend on MySQL.
class InventoryRepository
{
public:
	virtual ~InventoryRepository() = default;

	virtual std::vector<std::vector<std::string>> getAll() = 0;

	// Throws std::runtime_error if the database fails.
	virtual void add(Item item) = 0;
	virtual void add(string table = "inventory") = 0;
	// Throws std::runtime_error if the database fails.
	virtual bool remove(const std::string& sku) = 0;

	// Throws std::runtime_error if the database fails. 
	virtual bool updateField(const std::string& sku, const std::string& column, const std::string& newValue, string table = "inventory") = 0;

	virtual void importCsv(const std::string& filePath) = 0;

	virtual void clear(char& answer) = 0;

	//jl (3): this version basically isn't used? getItemInRepository is the alternative
	virtual bool isItemInRepository(const std::string& sku) = 0;
	//jl (3): im gonna freaking die because of pointer jank i can already see it now
	virtual Item* getItemInRepository(const std::string& sku) = 0;
};