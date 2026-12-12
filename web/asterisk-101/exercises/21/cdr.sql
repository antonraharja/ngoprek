-- Chapter 21: the database, its table and its users.
-- Replace both CHANGE-ME passwords, then run:
--   sudo mariadb < cdr.sql

CREATE DATABASE asteriskcdr CHARACTER SET utf8mb4;

CREATE TABLE asteriskcdr.cdr (
    id          INT UNSIGNED NOT NULL AUTO_INCREMENT PRIMARY KEY,
    start       DATETIME     NOT NULL,
    answer      DATETIME     NULL,
    end         DATETIME     NOT NULL,
    clid        VARCHAR(80)  NOT NULL DEFAULT '',
    src         VARCHAR(80)  NOT NULL DEFAULT '',
    dst         VARCHAR(80)  NOT NULL DEFAULT '',
    dcontext    VARCHAR(80)  NOT NULL DEFAULT '',
    channel     VARCHAR(80)  NOT NULL DEFAULT '',
    dstchannel  VARCHAR(80)  NOT NULL DEFAULT '',
    lastapp     VARCHAR(80)  NOT NULL DEFAULT '',
    lastdata    VARCHAR(255) NOT NULL DEFAULT '',
    duration    INT UNSIGNED NOT NULL DEFAULT 0,
    billsec     INT UNSIGNED NOT NULL DEFAULT 0,
    disposition VARCHAR(45)  NOT NULL DEFAULT '',
    accountcode VARCHAR(80)  NOT NULL DEFAULT '',
    uniqueid    VARCHAR(150) NOT NULL DEFAULT '',
    linkedid    VARCHAR(150) NOT NULL DEFAULT '',
    INDEX (start), INDEX (src), INDEX (dst)
);

-- Asterisk can only add records.
CREATE USER 'asterisk'@'localhost' IDENTIFIED BY 'CHANGE-ME-writer';
GRANT SELECT, INSERT ON asteriskcdr.cdr TO 'asterisk'@'localhost';

-- People and reports can only read them.
CREATE USER 'cdrreader'@'localhost' IDENTIFIED BY 'CHANGE-ME-reader';
GRANT SELECT ON asteriskcdr.cdr TO 'cdrreader'@'localhost';
