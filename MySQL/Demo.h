#pragma once
#include <iostream>
#include <mysql/jdbc.h>
#include "Menu.h"
#include "MenuCommands.h"
#include "MySqlInventoryRepository.h"

void _pop_database(sql::Connection* connection) {
    // bd: Statement used for establishing commands like CREATE or DROP.
    sql::Statement* stmt = nullptr;

    // bd: Resultset used for returing commands like SELECT.
    sql::ResultSet* res = nullptr;

    // bd: Create Schema test if test does not exist in current database
    stmt = connection->createStatement();
    (*stmt).execute("CREATE SCHEMA IF NOT EXISTS test;");
    connection->setSchema("test");

    //bd: Creates table inventory if does not exist and populates with keys.
    //jl (3): edited to match current database config, checked using DESCRIBE. hopefully actually works
    (*stmt).execute("CREATE TABLE IF NOT EXISTS inventory(sku VARCHAR(50) PRIMARY KEY, name VARCHAR(100) NOT NULL, description TEXT, baseCost DECIMAL(10, 2) NOT NULL, discountPercent DECIMAL(10, 6) DEFAULT 0.00, location VARCHAR(50), warehouse TEXT, count INT);");
    
    // New Table for images
    
    stmt = connection->createStatement();
    (*stmt).execute("CREATE TABLE IF NOT EXISTS part_images (sku varchar(50)PRIMARY KEY, image_url TEXT);");
    
    
    //CREATE TABLE IF NOT EXISTS parts_images (sku varchar(50)PRIMARY KEY, image_url TEXT, FOREIGN KEY(sku) REFERENCES inventory(sku)); (If we want to use foreign key)
    
    delete stmt;
    delete res;
    return;
}

void run() {
    sql::Driver* driver = sql::mysql::get_driver_instance();

    // bd: Statement used for establishing commands like CREATE or DROP.
    sql::Statement* stmt = nullptr;

    // bd: Resultset used for returing commands like SELECT.
    /*
    *  - Returning Query
        while ((*res).next()) {
            cout << (*res).getString("name") << endl;
        }
    */
    sql::ResultSet* res = nullptr;


    try {
        //
        sql::Connection* connection = driver->connect("127.0.0.1", "admin", "toor");
        stmt = (*connection).createStatement();
        cout << "\n\tConnection Success!\n"; //jl (3): uhhhh fixed typo mhm im so helpful
        Sleep(2000);
        cls();

        _pop_database(connection);
        // Ethan: the only place that picks MySQL (DIP) and lists the menu options (OCP)
        MySqlInventoryRepository repository(stmt);

        ViewCommand viewOption(repository);
        AddCommand addOption(repository);
        RemoveCommand removeOption(repository);
        EditCommand editOption(repository);
        ImportCommand importOption(repository);
        ClearCommand clearOption(repository);
        vector<MenuCommand*> commands = { &viewOption, &addOption, &removeOption, &editOption, &importOption, &clearOption };

        _menu_main(commands);

        delete connection;
    }
    catch (const sql::SQLException& error) {
        cerr << "SQL error: " << error.what() << '\n';

    }
    catch (const std::exception& error) {
        cerr << "Other error: " << error.what() << '\n';
    }

    return;
}