-- Project 05: how the support desk did in the last seven days.
-- Run with: mariadb -t -u cdrreader -p asteriskcdr < report.sql

-- One row per day: the calls that chose the queue, how many of them talked
-- to somebody, and the average and longest of these in seconds.
-- dst is the last extension of the caller: "1" is the queue, "nobody" means
-- that the queue ended without a conversation.
-- A call can have several rows, so count the different values of linkedid.
SELECT DATE(start)                                   AS day,
       COUNT(DISTINCT linkedid)                      AS calls,
       COUNT(DISTINCT IF(talked, linkedid, NULL))    AS talked,
       ROUND(AVG(IF(talked, billsec, NULL)))         AS average_seconds,
       MAX(IF(talked, billsec, NULL))                AS longest_seconds
FROM (SELECT start, linkedid, billsec,
             dst = '1' AND disposition = 'ANSWERED' AND dstchannel <> '' AS talked
      FROM cdr
      WHERE dcontext = 'support-desk'
        AND dst IN ('1', 'nobody')
        AND start >= CURDATE() - INTERVAL 7 DAY) AS queue_calls
GROUP BY day
ORDER BY day;

-- Callers who reached the voicemail. Some hang up without a message: the
-- messages themselves are in mailbox 5500.
SELECT MIN(start) AS start, src, MAX(billsec) AS billsec
FROM cdr
WHERE dcontext = 'support-desk'
  AND dst IN ('message', 'nobody')
  AND start >= CURDATE() - INTERVAL 7 DAY
GROUP BY linkedid, src
ORDER BY start DESC;
