
CREATE DATABASE IF NOT EXISTS test;
USE test;

CREATE TABLE inventory (
    sku VARCHAR(50) NOT NULL,
    name VARCHAR(100) NOT NULL,
    description TEXT,
    baseCost DECIMAL(10,2) NOT NULL,
    discountPercent DECIMAL(10,6) DEFAULT '0.000000',
    location VARCHAR(50) DEFAULT NULL,
    warehouse TEXT,
    `count` INT DEFAULT NULL,
    PRIMARY KEY (sku)
) ENGINE=InnoDB;

CREATE TABLE part_images (
    sku VARCHAR(50) NOT NULL,
    image_url TEXT,
    PRIMARY KEY (sku),
    CONSTRAINT part_images_ibfk_1
        FOREIGN KEY (sku) REFERENCES inventory (sku)
) ENGINE=InnoDB;

