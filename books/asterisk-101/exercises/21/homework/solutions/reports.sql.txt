-- Homework 21 -- solutions.
-- A call can have several rows, one for each phone it rang. All rows of a call
-- have the same linkedid, so COUNT(DISTINCT linkedid) counts calls, not rows.

-- Problem 1
SELECT start, src, dst, disposition, billsec
FROM cdr
WHERE start >= CURDATE()
ORDER BY start DESC;

-- Problem 2
SELECT accountcode, COUNT(DISTINCT linkedid) AS calls
FROM cdr
WHERE accountcode <> ''
GROUP BY accountcode
ORDER BY calls DESC;

-- Problem 3
SELECT DATE(start) AS day,
       COUNT(DISTINCT linkedid) AS calls,
       ROUND(100 * COUNT(DISTINCT IF(disposition = 'ANSWERED' AND dstchannel <> '',
                                      linkedid, NULL))
                 / COUNT(DISTINCT linkedid), 1) AS answered_percent
FROM cdr
GROUP BY day
ORDER BY day;

-- Challenge
SELECT HOUR(start) AS hour, COUNT(DISTINCT linkedid) AS calls
FROM cdr
GROUP BY hour
ORDER BY hour;
