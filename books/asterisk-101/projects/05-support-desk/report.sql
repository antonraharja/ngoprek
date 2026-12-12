-- Project 05: how the support desk did in the last seven days.
-- Run with: mariadb -t -u cdrreader -p asteriskcdr < report.sql

-- One row per day: the calls that reached the queue, how many of them talked
-- to somebody, and the average and longest of these in seconds.
-- A call can have several rows, so count the different values of linkedid.
SELECT DATE(start)                                   AS day,
       COUNT(DISTINCT linkedid)                      AS calls,
       COUNT(DISTINCT IF(talked, linkedid, NULL))    AS talked,
       ROUND(AVG(IF(talked, billsec, NULL)))         AS average_seconds,
       MAX(IF(talked, billsec, NULL))                AS longest_seconds
FROM (SELECT start, linkedid, billsec,
             disposition = 'ANSWERED' AND dstchannel <> '' AS talked
      FROM cdr
      WHERE lastapp = 'Queue'
        AND start >= CURDATE() - INTERVAL 7 DAY) AS queue_calls
GROUP BY day
ORDER BY day;

-- Callers who ended up in voicemail: call them back.
SELECT start, src, billsec
FROM cdr
WHERE lastapp = 'VoiceMail'
  AND lastdata LIKE '5500@office%'
  AND start >= CURDATE() - INTERVAL 7 DAY
ORDER BY start DESC;
