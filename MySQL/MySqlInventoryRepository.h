#pragma once
// Ethan: DIP. The MySQL version of InventoryRepository.
// The SQL below was moved here from Database.cpp

#include <memory>
#include <stdexcept>
#include <string>
#include <vector>
#include <mysql/jdbc.h>
#include "InventoryRepository.h"
#include <fstream>
#include <sstream>
#include <limits>

class MySqlInventoryRepository : public InventoryRepository
{
public:
	// Uses the same statement run() already created.
	explicit MySqlInventoryRepository(sql::Statement* stmt) : _stmt(stmt) {}

	// From inv_view
	std::vector<std::vector<std::string>> getAll() override
	{
		std::vector<std::vector<std::string>> rows;
		sql::ResultSet* res = (*_stmt).executeQuery("SELECT * FROM inventory;");
		//Greg - Getting the metadata to then get the column data to remove any hard-coded constants
		sql::ResultSetMetaData* metaData = res->getMetaData();

		int numColumns = metaData->getColumnCount();

		while ((*res).next()) {
			std::vector<std::string> row;
			for (int i = 1; i < numColumns + 1; i++) {
				row.push_back((*res).getString(i));
			}
			rows.push_back(row);
		}
		return rows;
	}

	// From inv_add
	// Ethan: DIP. Now uses a prepared statement like remove() and updateField(), so the SQL
	// is written here instead of being built by Item::GetSummary(). Item no longer knows SQL.
	void add(Item item) override
	{
		try {
			//getting the connection so we can use prepared statement. 
			sql::Connection* connection = _stmt->getConnection(); //jl (3): appending do prepared statement
			std::string query = "INSERT INTO inventory (sku, name, description, baseCost, discountPercent, location, warehouse, count) VALUES (?, ?, ?, ?, ?, ?, ?, ?)";

			std::unique_ptr<sql::PreparedStatement> pstmt(connection->prepareStatement(query));

			pstmt->setString(1, item.GetSKU());
			pstmt->setString(2, item.GetName());
			pstmt->setString(3, item.GetDescription());
			pstmt->setDouble(4, item.GetBaseCost());
			pstmt->setDouble(5, item.GetDiscountPercent());
			pstmt->setString(6, item.GetLocation());
			pstmt->setString(7, item.GetWarehouse());
			pstmt->setInt(8, item.GetCount());

			pstmt->executeUpdate();

			// jl (3): awful mimicking of .py
			if (item.GetImageURL() != "")
			{
				std::string query2 = "INSERT INTO part_images (sku, image_url) VALUES (?, ?)";
				std::unique_ptr<sql::PreparedStatement> pstmt2(connection->prepareStatement(query2));

				pstmt2->setString(1, item.GetSKU());
				pstmt2->setString(2, item.GetImageURL());

				pstmt2->executeUpdate();
			}
		}
		catch (sql::SQLException& e) {
			// Ethan: LSP. Rethrown as a standard error, same as remove() and updateField(),
			// so every method fails the way InventoryRepository says it does.
			throw std::runtime_error(e.what());
		}
	}

	// From inv_del
	bool remove(const std::string& sku) override
	{
		try {
			//getting the connection so we can use prepared statements
			sql::Connection* connection = _stmt->getConnection();
			std::string query = "DELETE FROM inventory WHERE sku = ?";

			std::unique_ptr<sql::PreparedStatement> pstmt(connection->prepareStatement(query));

			//ind parameters safely
			pstmt->setString(1, sku);

			int rowsAffected = pstmt->executeUpdate();

			//if true the value will be more than 0, meaning our database was updated
			return rowsAffected > 0;
		}
		catch (sql::SQLException& e) {
			// Ethan: rethrown as a standard error so inv_del can catch it without knowing MySQL stuff.
			throw std::runtime_error(e.what());
		}
	}

	// From inv_edit
	bool updateField(const std::string& sku, const std::string& column, const std::string& newValue, string table) override
	{
		try {
			//getting the connection so we can use prepared statements
			sql::Connection* connection = _stmt->getConnection();
			std::string query = "UPDATE "+ table +" SET " + column + " = ? WHERE sku = ?";

			std::unique_ptr<sql::PreparedStatement> pstmt(connection->prepareStatement(query));

			//ind parameters safely
			pstmt->setString(1, newValue);
			pstmt->setString(2, sku);

			int rowsAffected = pstmt->executeUpdate();

			//if true the value will be more than 0, meaning our database was updated
			return rowsAffected > 0;
		}
		catch (sql::SQLException& e) {
			// Ethan: Rethrown as a standard error so inv_edit can catch it.
			throw std::runtime_error(e.what());
		}
	}
	
	void add(string table) override {
		try {
			sql::Connection* connection = _stmt->getConnection();
			std::string query = "INSERT INTO "+ table +" (sku) SELECT sku from inventory";
			sql::Statement* pstmt;
			pstmt = (connection->createStatement());
			(*pstmt).execute(query);

		}
		catch (const sql::SQLException& e) {
			std::cerr << "\n\tDatabase Connection Error: " << e.what() << "\n";
		}
	}

	// From clear
	void clear(char& answer) override {
		if (answer == 'Y') {
			char answer = inputChar("\n\tAre you really sure? ('Y' or 'N'): ", 'Y', 'N');
			
			if (answer == 'N') {
				return;
			}

			try {
				sql::Connection* connection = _stmt->getConnection();
				//std::string query = "DROP TABLE IF EXISTS `parts_images`"; 
				std::string query = "DROP TABLE IF EXISTS `inventory`";
				sql::Statement* pstmt; 
				pstmt = (connection->createStatement());
				(*pstmt).execute(query);

				query = "CREATE TABLE IF NOT EXISTS inventory(sku VARCHAR(50) PRIMARY KEY, name VARCHAR(100) NOT NULL, description TEXT, baseCost DECIMAL(10, 2) NOT NULL, discountPercent DECIMAL(10, 6) DEFAULT 0.00, location VARCHAR(50), warehouse TEXT, count INT);";
				pstmt = (connection->createStatement());
				(*pstmt).execute(query);

			}
			catch (const sql::SQLException& e) {
				std::cerr << "\n\tDatabase Connection Error: " << e.what() << "\n";
				}

		} else {

		
		}
		
	}



	// From CSV Import
	void importCsv(const std::string& filePath) override
	{
		std::ifstream file(filePath);
		if (!file.is_open()) {
			std::cerr << "\n\tError: Could not open file at path: " << filePath << "\n";
			std::cout << "\tPress Enter to continue...";
			std::cin.get();
			return;
		}

		std::string line;
		int successCount = 0;
		int errorCount = 0;

		try {
			sql::Connection* connection = _stmt->getConnection();

			// Updated query for all 8 columns
			std::string query = "INSERT INTO inventory (sku, name, description, baseCost, discountPercent, location, warehouse, count) "
				"VALUES (?, ?, ?, ?, ?, ?, ?, ?) "
				"ON DUPLICATE KEY UPDATE "
				"name = VALUES(name), "
				"description = VALUES(description), "
				"baseCost = VALUES(baseCost), "
				"discountPercent = VALUES(discountPercent), "
				"location = VALUES(location), "
				"warehouse = VALUES(warehouse), "
				"count = VALUES(count)";

			std::unique_ptr<sql::PreparedStatement> pstmt(connection->prepareStatement(query));

			// Skip header row
			if (std::getline(file, line)) {
				// Header skipped
			}

			while (std::getline(file, line)) {
				if (line.empty()) continue;

				std::stringstream ss(line);
				std::string sku, name, description, baseCostStr, discountPercentStr, location, warehouse, countStr;

				// Parse all 8 comma-separated values in exact order
				if (std::getline(ss, sku, ',') &&
					std::getline(ss, name, ',') &&
					std::getline(ss, description, ',') &&
					std::getline(ss, baseCostStr, ',') &&
					std::getline(ss, discountPercentStr, ',') &&
					std::getline(ss, location, ',') &&
					std::getline(ss, warehouse, ',') &&
					std::getline(ss, countStr, ',')) {

					try {
						// Bind parameters sequentially (1-indexed)
						pstmt->setString(1, sku);
						pstmt->setString(2, name);
						pstmt->setString(3, description);
						pstmt->setDouble(4, std::stod(baseCostStr));
						pstmt->setDouble(5, std::stod(discountPercentStr));
						pstmt->setString(6, location);
						pstmt->setString(7, warehouse);
						pstmt->setInt(8, std::stoi(countStr));

						pstmt->executeUpdate();
						successCount++;
					}
					catch (...) {
						errorCount++;
					}
				}
				else {
					errorCount++;
				}
			}

			file.close();
			std::cout << "\n\tCSV Import Complete!\n";
			std::cout << "\tSuccessfully imported/updated: " << successCount << " rows.\n";
			if (errorCount > 0) {
				std::cout << "\tSkipped/Failed rows: " << errorCount << "\n";
			}
			add("part_images");
		}
		catch (const sql::SQLException& e) {
			std::cerr << "\n\tDatabase Connection Error: " << e.what() << "\n";
		}
	}
	//jl (3): probably could have both of these functions have a parent function which does the statement to not repeat code? idt itd help tho
	//		  clarity of the project is much more important than technical saved space
	//		  also lowkey this function isnt really tested; getItemInRepository() satisfies all uses
	bool isItemInRepository(const std::string& sku) override
	{
		try {
			sql::Connection* connection = _stmt->getConnection();

			//jl (3): might be a better way to do this? whatever we out of time
			std::string query = "SELECT 1 FROM test.inventory WHERE sku = ? LIMIT 1";

			std::unique_ptr<sql::PreparedStatement> pstmt(connection->prepareStatement(query));

			pstmt->setString(1, sku);

			sql::ResultSet* res = pstmt->executeQuery();

			return (res->rowsCount() > 0);

		}
		catch (sql::SQLException& e) {
			throw std::runtime_error(e.what());
		}
		return false;
	}
	// jl (3): its YOUR responsibility to clean up this pointer that comes outta this, caller
	Item* getItemInRepository(const std::string& sku) override
	{
		try {
			sql::Connection* connection = _stmt->getConnection();

			std::string query = "SELECT * FROM test.inventory WHERE sku = ? LIMIT 1";

			std::unique_ptr<sql::PreparedStatement> pstmt(connection->prepareStatement(query));

			pstmt->setString(1, sku);

			sql::ResultSet* res = pstmt->executeQuery();

			if (res->rowsCount() > 0)
			{
				res->next();
				Item* item = new Item;
				// jl (3): this is HORRIBLY hard coded, but idk what my options are besides making a redundant search function to match with MySql schema
				int index = 1;
				item->SetSKU(res->getString(index++));
				item->SetName(res->getString(index++));
				item->SetDescription(res->getString(index++));
				item->SetBaseCost(stod(res->getString(index++)));
				item->SetDiscountPercent(stod(res->getString(index++)));
				item->SetLocation(res->getString(index++));
				item->SetWarehouse(res->getString(index++));
				item->SetCount(stoi(res->getString(index++)));
				return item;
			}
			//jl (3): prior code had a console warning when item not found; decided not to keep, for cases where warning is undesired
		}
		catch (sql::SQLException& e) {
			throw std::runtime_error(e.what());
		}
		return nullptr;
	}
private:
	sql::Statement* _stmt;
};