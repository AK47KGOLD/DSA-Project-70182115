-- MySQL dump 10.13  Distrib 8.0.46, for Win64 (x86_64)
--
-- Host: 127.0.0.1    Database: online_voting_system
-- ------------------------------------------------------
-- Server version	8.0.46

/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!50503 SET NAMES utf8mb4 */;
/*!40103 SET @OLD_TIME_ZONE=@@TIME_ZONE */;
/*!40103 SET TIME_ZONE='+00:00' */;
/*!40014 SET @OLD_UNIQUE_CHECKS=@@UNIQUE_CHECKS, UNIQUE_CHECKS=0 */;
/*!40014 SET @OLD_FOREIGN_KEY_CHECKS=@@FOREIGN_KEY_CHECKS, FOREIGN_KEY_CHECKS=0 */;
/*!40101 SET @OLD_SQL_MODE=@@SQL_MODE, SQL_MODE='NO_AUTO_VALUE_ON_ZERO' */;
/*!40111 SET @OLD_SQL_NOTES=@@SQL_NOTES, SQL_NOTES=0 */;

--
-- Current Database: `online_voting_system`
--

CREATE DATABASE /*!32312 IF NOT EXISTS*/ `online_voting_system` /*!40100 DEFAULT CHARACTER SET utf8mb4 COLLATE utf8mb4_0900_ai_ci */ /*!80016 DEFAULT ENCRYPTION='N' */;

USE `online_voting_system`;

--
-- Table structure for table `admin`
--

DROP TABLE IF EXISTS `admin`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `admin` (
  `Admin_ID` int NOT NULL,
  `Username` varchar(50) NOT NULL,
  `Role` varchar(30) NOT NULL,
  PRIMARY KEY (`Admin_ID`),
  UNIQUE KEY `Username` (`Username`),
  CONSTRAINT `chk_admin_role` CHECK ((`Role` in (_utf8mb4'Super Admin',_utf8mb4'Election Officer',_utf8mb4'Auditor')))
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `admin`
--

LOCK TABLES `admin` WRITE;
/*!40000 ALTER TABLE `admin` DISABLE KEYS */;
INSERT INTO `admin` VALUES (1,'ali_super','Super Admin'),(2,'sara_officer','Election Officer');
/*!40000 ALTER TABLE `admin` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `admin_contact`
--

DROP TABLE IF EXISTS `admin_contact`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `admin_contact` (
  `Admin_ID` int NOT NULL,
  `Contact_Number` varchar(20) NOT NULL,
  PRIMARY KEY (`Admin_ID`,`Contact_Number`),
  CONSTRAINT `fk_admin_contact_admin` FOREIGN KEY (`Admin_ID`) REFERENCES `admin` (`Admin_ID`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `admin_contact`
--

LOCK TABLES `admin_contact` WRITE;
/*!40000 ALTER TABLE `admin_contact` DISABLE KEYS */;
INSERT INTO `admin_contact` VALUES (1,'0300-1112233'),(2,'0321-4445566');
/*!40000 ALTER TABLE `admin_contact` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `audit_log`
--

DROP TABLE IF EXISTS `audit_log`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `audit_log` (
  `Admin_ID` int NOT NULL,
  `Log_Sequence_No` int NOT NULL,
  `Action_Type` varchar(100) NOT NULL,
  `Timestamp` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  `IP_Address` varchar(45) NOT NULL,
  PRIMARY KEY (`Admin_ID`,`Log_Sequence_No`),
  CONSTRAINT `fk_audit_log_admin` FOREIGN KEY (`Admin_ID`) REFERENCES `admin` (`Admin_ID`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `audit_log`
--

LOCK TABLES `audit_log` WRITE;
/*!40000 ALTER TABLE `audit_log` DISABLE KEYS */;
INSERT INTO `audit_log` VALUES (1,1,'CREATE_ELECTION','2026-12-09 19:17:35','192.168.1.10'),(2,1,'VERIFY_VOTER','2026-12-09 19:17:35','192.168.1.15'),(2,2,'CREATE_ELECTION','2026-12-09 19:23:11','192.168.1.15'),(2,3,'RECORD_VOTE_ELECTION_301','2026-12-10 15:34:43','10.0.0.55'),(2,4,'UPDATE_ELECTION_STATUS_Active','2026-12-10 15:34:43','10.0.0.55'),(2,5,'UNDO_ELECTION_STATUS_Upcoming','2026-12-10 15:34:43','10.0.0.55'),(2,6,'UPDATE_ELECTION_STATUS_Active','2026-12-10 15:40:32','10.0.0.55'),(2,7,'UNDO_ELECTION_STATUS_Upcoming','2026-12-10 15:40:32','10.0.0.55'),(2,8,'REGISTER_VOTER_3520255348841','2026-12-14 11:55:51','10.0.0.10'),(2,9,'ENROLL_VOTER_35202-5534884-1_E302','2026-12-14 12:12:54','10.0.0.10'),(2,10,'RECORD_VOTE_ELECTION_302','2026-12-14 12:18:39','10.0.0.55'),(2,11,'REGISTER_VOTER_35202-5543884-1','2026-12-14 12:34:26','10.0.0.1'),(2,12,'DELETE_VOTER_35202-5543884-1','2026-12-14 12:34:59','10.0.0.1');
/*!40000 ALTER TABLE `audit_log` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `candidate`
--

DROP TABLE IF EXISTS `candidate`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `candidate` (
  `Candidate_ID` int NOT NULL,
  `First_Name` varchar(50) NOT NULL,
  `Last_Name` varchar(50) NOT NULL,
  `Manifesto` text,
  `Party_ID` int DEFAULT NULL,
  PRIMARY KEY (`Candidate_ID`),
  KEY `fk_candidate_party` (`Party_ID`),
  CONSTRAINT `fk_candidate_party` FOREIGN KEY (`Party_ID`) REFERENCES `party` (`Party_ID`) ON DELETE SET NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `candidate`
--

LOCK TABLES `candidate` WRITE;
/*!40000 ALTER TABLE `candidate` DISABLE KEYS */;
INSERT INTO `candidate` VALUES (201,'Usman','Tariq','Education and digital governance reform',101),(202,'Ayesha','Malik','Economic growth and healthcare access',102),(203,'Bilal','Ahmed','Clean energy and local infrastructure',NULL);
/*!40000 ALTER TABLE `candidate` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `candidate_qualification`
--

DROP TABLE IF EXISTS `candidate_qualification`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `candidate_qualification` (
  `Candidate_ID` int NOT NULL,
  `Qualification` varchar(100) NOT NULL,
  PRIMARY KEY (`Candidate_ID`,`Qualification`),
  CONSTRAINT `fk_cand_qual_candidate` FOREIGN KEY (`Candidate_ID`) REFERENCES `candidate` (`Candidate_ID`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `candidate_qualification`
--

LOCK TABLES `candidate_qualification` WRITE;
/*!40000 ALTER TABLE `candidate_qualification` DISABLE KEYS */;
INSERT INTO `candidate_qualification` VALUES (201,'MSc Public Policy'),(202,'LLB Law'),(203,'BSc Civil Engineering');
/*!40000 ALTER TABLE `candidate_qualification` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `casts_vote`
--

DROP TABLE IF EXISTS `casts_vote`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `casts_vote` (
  `Voter_ID` varchar(20) NOT NULL,
  `Candidate_ID` int NOT NULL,
  `Vote_Timestamp` datetime NOT NULL DEFAULT CURRENT_TIMESTAMP,
  PRIMARY KEY (`Voter_ID`,`Candidate_ID`),
  KEY `fk_casts_vote_candidate` (`Candidate_ID`),
  CONSTRAINT `fk_casts_vote_candidate` FOREIGN KEY (`Candidate_ID`) REFERENCES `candidate` (`Candidate_ID`) ON DELETE RESTRICT,
  CONSTRAINT `fk_casts_vote_voter` FOREIGN KEY (`Voter_ID`) REFERENCES `voter` (`Voter_ID`) ON DELETE RESTRICT
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `casts_vote`
--

LOCK TABLES `casts_vote` WRITE;
/*!40000 ALTER TABLE `casts_vote` DISABLE KEYS */;
INSERT INTO `casts_vote` VALUES ('35202-1234567-1',201,'2026-12-09 19:17:35'),('35202-5534884-1',203,'2026-12-14 12:18:39'),('35202-7654321-2',202,'2026-12-09 19:17:35'),('61101-9876543-3',203,'2026-12-10 15:34:43');
/*!40000 ALTER TABLE `casts_vote` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `contests_in`
--

DROP TABLE IF EXISTS `contests_in`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `contests_in` (
  `Candidate_ID` int NOT NULL,
  `Election_ID` int NOT NULL,
  `Total_Votes_Received` int NOT NULL DEFAULT '0',
  PRIMARY KEY (`Candidate_ID`,`Election_ID`),
  KEY `fk_contests_in_election` (`Election_ID`),
  CONSTRAINT `fk_contests_in_candidate` FOREIGN KEY (`Candidate_ID`) REFERENCES `candidate` (`Candidate_ID`) ON DELETE CASCADE,
  CONSTRAINT `fk_contests_in_election` FOREIGN KEY (`Election_ID`) REFERENCES `election` (`Election_ID`) ON DELETE CASCADE,
  CONSTRAINT `chk_total_votes` CHECK ((`Total_Votes_Received` >= 0))
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `contests_in`
--

LOCK TABLES `contests_in` WRITE;
/*!40000 ALTER TABLE `contests_in` DISABLE KEYS */;
INSERT INTO `contests_in` VALUES (201,301,1),(201,302,0),(202,301,1),(203,301,1),(203,302,1);
/*!40000 ALTER TABLE `contests_in` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `election`
--

DROP TABLE IF EXISTS `election`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `election` (
  `Election_ID` int NOT NULL,
  `Title` varchar(150) NOT NULL,
  `Election_Date` date NOT NULL,
  `Start_Time` time NOT NULL,
  `End_Time` time NOT NULL,
  `Status` varchar(20) NOT NULL DEFAULT 'Upcoming',
  `Admin_ID` int NOT NULL,
  PRIMARY KEY (`Election_ID`),
  KEY `fk_election_admin` (`Admin_ID`),
  CONSTRAINT `fk_election_admin` FOREIGN KEY (`Admin_ID`) REFERENCES `admin` (`Admin_ID`) ON DELETE RESTRICT,
  CONSTRAINT `chk_election_status` CHECK ((`Status` in (_utf8mb4'Upcoming',_utf8mb4'Active',_utf8mb4'Closed'))),
  CONSTRAINT `chk_election_time` CHECK ((`End_Time` > `Start_Time`))
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `election`
--

LOCK TABLES `election` WRITE;
/*!40000 ALTER TABLE `election` DISABLE KEYS */;
INSERT INTO `election` VALUES (301,'General National Election 2026','2026-12-15','08:00:00','17:00:00','Active',1),(302,'Provincial Assembly By-Election 2027','2027-02-20','09:00:00','17:00:00','Upcoming',2);
/*!40000 ALTER TABLE `election` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `participates_in`
--

DROP TABLE IF EXISTS `participates_in`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `participates_in` (
  `Voter_ID` varchar(20) NOT NULL,
  `Election_ID` int NOT NULL,
  PRIMARY KEY (`Voter_ID`,`Election_ID`),
  KEY `fk_participates_in_election` (`Election_ID`),
  CONSTRAINT `fk_participates_in_election` FOREIGN KEY (`Election_ID`) REFERENCES `election` (`Election_ID`) ON DELETE CASCADE,
  CONSTRAINT `fk_participates_in_voter` FOREIGN KEY (`Voter_ID`) REFERENCES `voter` (`Voter_ID`) ON DELETE CASCADE
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `participates_in`
--

LOCK TABLES `participates_in` WRITE;
/*!40000 ALTER TABLE `participates_in` DISABLE KEYS */;
INSERT INTO `participates_in` VALUES ('35202-1234567-1',301),('35202-7654321-2',301),('61101-9876543-3',301),('35202-1234567-1',302),('35202-5534884-1',302),('61101-9876543-3',302);
/*!40000 ALTER TABLE `participates_in` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `party`
--

DROP TABLE IF EXISTS `party`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `party` (
  `Party_ID` int NOT NULL,
  `Party_Name` varchar(100) NOT NULL,
  `Election_Symbol` varchar(50) NOT NULL,
  `Headquarters_City` varchar(60) NOT NULL,
  `Headquarters_Address` varchar(200) NOT NULL,
  PRIMARY KEY (`Party_ID`),
  UNIQUE KEY `Party_Name` (`Party_Name`),
  UNIQUE KEY `Election_Symbol` (`Election_Symbol`)
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `party`
--

LOCK TABLES `party` WRITE;
/*!40000 ALTER TABLE `party` DISABLE KEYS */;
INSERT INTO `party` VALUES (101,'Progressive Alliance','Crescent Star','Lahore','45 Mall Road'),(102,'National Reform Party','Rising Sun','Islamabad','12 Blue Area');
/*!40000 ALTER TABLE `party` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Table structure for table `voter`
--

DROP TABLE IF EXISTS `voter`;
/*!40101 SET @saved_cs_client     = @@character_set_client */;
/*!50503 SET character_set_client = utf8mb4 */;
CREATE TABLE `voter` (
  `Voter_ID` varchar(20) NOT NULL,
  `First_Name` varchar(50) NOT NULL,
  `Last_Name` varchar(50) NOT NULL,
  `DOB` date NOT NULL,
  `Email` varchar(100) NOT NULL,
  `Constituency` varchar(80) NOT NULL,
  `Has_Voted` tinyint(1) NOT NULL DEFAULT '0',
  `Admin_ID` int NOT NULL,
  `Verification_Date` date NOT NULL,
  PRIMARY KEY (`Voter_ID`),
  UNIQUE KEY `Email` (`Email`),
  KEY `fk_voter_admin` (`Admin_ID`),
  CONSTRAINT `fk_voter_admin` FOREIGN KEY (`Admin_ID`) REFERENCES `admin` (`Admin_ID`) ON DELETE RESTRICT
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_0900_ai_ci;
/*!40101 SET character_set_client = @saved_cs_client */;

--
-- Dumping data for table `voter`
--

LOCK TABLES `voter` WRITE;
/*!40000 ALTER TABLE `voter` DISABLE KEYS */;
INSERT INTO `voter` VALUES ('35202-1234567-1','Hamza','Raza','1998-05-14','hamza.raza@email.com','NA-128 Lahore',1,2,'2026-11-20'),('35202-5534884-1','Muhammad','Abbas','2004-10-10','khokharsahab552@gmail.com','NA-128 Lahore',1,2,'2026-12-14'),('35202-7654321-2','Zainab','Sheikh','2001-09-22','zainab.s@email.com','NA-128 Lahore',1,2,'2026-11-21'),('61101-9876543-3','Omer','Farooq','1995-02-10','omer.f@email.com','NA-48 Islamabad',1,1,'2026-11-22');
/*!40000 ALTER TABLE `voter` ENABLE KEYS */;
UNLOCK TABLES;

--
-- Dumping events for database 'online_voting_system'
--

--
-- Dumping routines for database 'online_voting_system'
--
/*!40103 SET TIME_ZONE=@OLD_TIME_ZONE */;

/*!40101 SET SQL_MODE=@OLD_SQL_MODE */;
/*!40014 SET FOREIGN_KEY_CHECKS=@OLD_FOREIGN_KEY_CHECKS */;
/*!40014 SET UNIQUE_CHECKS=@OLD_UNIQUE_CHECKS */;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
/*!40111 SET SQL_NOTES=@OLD_SQL_NOTES */;

-- Dump completed on 2026-12-14 16:15:37
