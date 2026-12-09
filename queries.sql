
USE test;

-- 1. Display all inventory items
SELECT *
FROM inventory;

-- 2. Search inventory by item name
SELECT *
FROM inventory
WHERE name LIKE '%Radiator%';

-- 3. Display items with low stock
SELECT sku, name, warehouse, location, `count`
FROM inventory
WHERE `count` <= 5;

-- 4. Display inventory from a specific warehouse
SELECT *
FROM inventory
WHERE warehouse = 'North Facility';

-- 5. Display inventory with its image URL
SELECT i.sku, i.name, i.`count`, p.image_url
FROM inventory i
LEFT JOIN part_images p ON i.sku = p.sku;




