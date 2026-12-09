/*M!999999\- enable the sandbox mode */ 
-- MariaDB dump 10.19  Distrib 10.5.29-MariaDB, for Linux (x86_64)
--
-- Host: group-5-databasee.cf2gsswo4zak.us-west-1.rds.amazonaws.com    Database: test
-- ------------------------------------------------------
-- Server version	8.4.11

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Dumping data for table `inventory`
--

LOCK TABLES `inventory` WRITE;
/*!40000 ALTER TABLE `inventory` DISABLE KEYS */;
INSERT INTO `inventory` (`sku`, `name`, `description`, `baseCost`, `discountPercent`, `location`, `warehouse`, `count`) VALUES ('061','Claw Hammer','16oz steel claw hammer with rubber grip',12.50,10.000000,'11D','Montclair',5),('063','Measuring Tape','25-foot locking tape measure',7.25,5.000000,'16O','Anacrime',2),('067','67 lithium batteries','67',0.67,67.000000,'CSUF ','Fullerton',67),('075','Cordless Drill','20V max brushless drill with battery and charger',74.50,12.000000,'Aisle 2','North Facility',18),('076','Safety Glasses','Anti-fog clear wrap-around safety eyewear',3.25,0.000000,'Aisle 5','South Facility',150),('077','Circular Saw','7-1/4 inch 15-amp heavy duty wood cutting saw',89.00,10.000000,'Aisle 2','North Facility',9),('078','Work Gloves','Genuine leather heavy-duty utility gloves',11.50,5.000000,'Aisle 6','South Facility',65),('079','Step Ladder','6-foot aluminum folding stepladder',45.00,8.000000,'Aisle 1','North Facility',14),('093','bingussss','Joker!',2.65,0.000000,'test','boom',660),('094','Cats','Tabby cats',190.00,5.000000,'Aisle 2','North Facility',100),('159','Thanos Infinity Gauntlet','Thanos Gauntlet containing the 6 infinity stones of space, time, power, reality, soul and mind.',6.00,0.000000,NULL,NULL,NULL),('17','Stardust','For all your dreams~',4.00,0.000000,'','',9999),('555','classroom','Room to host classes, packaged in a really big cardboard box',99999999.99,0.000000,'Here','Fullerton',12),('6671484','Oginni’s Engine','6 cylinder engine ',5000.00,0.000000,'Somewhere','Fullerton',4);
/*!40000 ALTER TABLE `inventory` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Dumping data for table `part_images`
--

LOCK TABLES `part_images` WRITE;
/*!40000 ALTER TABLE `part_images` DISABLE KEYS */;
INSERT INTO `part_images` (`sku`, `image_url`) VALUES ('079','https://imgs.search.brave.com/MAKH4GuUZ5OuBB26nDclRO3-NYefuvmpWwGMpDTEkTA/rs:fit:860:0:0:0/g:ce/aHR0cHM6Ly9pLmlt/Z2ZsaXAuY29tLzF2/M2p4eS5qcGc'),('093','https://media4.giphy.com/media/v1.Y2lkPTc5MGI3NjExMWEyYzl2M2gwZTE3M3ZmMTF5ZHF6bzU1bnN0N2JweW9iMTJ3M2kycSZlcD12MV9pbnRlcm5hbF9naWZfYnlfaWQmY3Q9Zw/Fu3OjBQiCs3s0ZuLY3/giphy.gif'),('17','https://news.fit.edu/wp-content/uploads/2015/10/Pink-and-purple-stardust-wallpaper.jpg');
/*!40000 ALTER TABLE `part_images` ENABLE KEYS */;
UNLOCK TABLES;
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- Dump completed on 2026-12-09  5:30:59
