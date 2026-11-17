-- Keep a log of any SQL queries you execute as you solve the mystery.

-- Step 1: Find the crime scene report for the theft on July 28, 2025 on Humphrey Street
SELECT description
  FROM crime_scene_reports
 WHERE year = 2025 AND month = 7 AND day = 28
   AND street = 'Humphrey Street';
-- Finding: Theft took place at 10:15am at the Humphrey Street bakery. 3 witnesses were interviewed.

-- Step 2: Read interviews from the 3 witnesses given on July 28, 2025
SELECT name, transcript
  FROM interviews
 WHERE year = 2025 AND month = 7 AND day = 28;
-- Key Clues:
-- 1. Ruth: Within 10 minutes of theft (10:15am - 10:25am), thief got into a car in bakery parking lot and drove away.
-- 2. Eugene: Recognized thief. Saw thief withdrawing money at ATM on Leggett Street earlier that morning.
-- 3. Raymond: Thief made a phone call under 1 min as they left bakery. Thief planned to take earliest flight out of Fiftyville on July 29, 2025 and asked accomplice to buy the ticket.

-- Step 3: Find license plates leaving bakery parking lot between 10:15am and 10:25am
SELECT name
  FROM people
  JOIN bakery_security_logs ON people.license_plate = bakery_security_logs.license_plate
 WHERE year = 2025 AND month = 7 AND day = 28
   AND hour = 10 AND minute BETWEEN 15 AND 25
   AND activity = 'exit';

-- Step 4: Find people who withdrew money at ATM on Leggett Street on July 28, 2025
SELECT name
  FROM people
  JOIN bank_accounts ON people.id = bank_accounts.person_id
  JOIN atm_transactions ON bank_accounts.account_number = atm_transactions.account_number
 WHERE year = 2025 AND month = 7 AND day = 28
   AND atm_location = 'Leggett Street'
   AND transaction_type = 'withdraw';

-- Step 5: Find people who made a phone call under 1 minute on July 28, 2025
SELECT name
  FROM people
  JOIN phone_calls ON people.phone_number = phone_calls.caller
 WHERE year = 2025 AND month = 7 AND day = 28
   AND duration < 60;

-- Step 6: Find passengers on the earliest flight out of Fiftyville on July 29, 2025
SELECT name
  FROM people
  JOIN passengers ON people.passport_number = passengers.passport_number
 WHERE flight_id = (
    SELECT id
      FROM flights
     WHERE year = 2025 AND month = 7 AND day = 29
     ORDER BY hour, minute
     LIMIT 1
);

-- Step 7: Combine all 4 clues to identify the THIEF
SELECT name
  FROM people
  JOIN bakery_security_logs ON people.license_plate = bakery_security_logs.license_plate
  JOIN bank_accounts ON people.id = bank_accounts.person_id
  JOIN atm_transactions ON bank_accounts.account_number = atm_transactions.account_number
  JOIN phone_calls ON people.phone_number = phone_calls.caller
  JOIN passengers ON people.passport_number = passengers.passport_number
 WHERE bakery_security_logs.year = 2025 AND bakery_security_logs.month = 7 AND bakery_security_logs.day = 28
   AND bakery_security_logs.hour = 10 AND bakery_security_logs.minute BETWEEN 15 AND 25
   AND bakery_security_logs.activity = 'exit'
   AND atm_transactions.year = 2025 AND atm_transactions.month = 7 AND atm_transactions.day = 28
   AND atm_transactions.atm_location = 'Leggett Street' AND atm_transactions.transaction_type = 'withdraw'
   AND phone_calls.year = 2025 AND phone_calls.month = 7 AND phone_calls.day = 28 AND phone_calls.duration < 60
   AND passengers.flight_id = (
       SELECT id FROM flights
        WHERE year = 2025 AND month = 7 AND day = 29
        ORDER BY hour, minute LIMIT 1
   );
-- Result: Bruce is the THIEF!

-- Step 8: Find Destination City for the earliest flight on July 29, 2025
SELECT city
  FROM airports
 WHERE id = (
    SELECT destination_airport_id
      FROM flights
     WHERE year = 2025 AND month = 7 AND day = 29
     ORDER BY hour, minute
     LIMIT 1
);
-- Result: New York City!

-- Step 9: Find Accomplice (person Bruce called for < 60 seconds on July 28, 2025)
SELECT name
  FROM people
 WHERE phone_number = (
    SELECT receiver
      FROM phone_calls
     WHERE caller = (SELECT phone_number FROM people WHERE name = 'Bruce')
       AND year = 2025 AND month = 7 AND day = 28
       AND duration < 60
);
-- Result: Robin is the ACCOMPLICE!
