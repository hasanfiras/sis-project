
\set ON_ERROR_STOP on

BEGIN;

-- Test 1: Create student
INSERT INTO students
(student_number, first_name, last_name, email, department)
VALUES
('TEST001', 'Test', 'Student',
 'test001@example.com', 'Computer Engineering');

DO $$
BEGIN
    IF NOT EXISTS (
        SELECT 1 FROM students
        WHERE student_number = 'TEST001'
    ) THEN
        RAISE EXCEPTION 'Test 1 failed';
    END IF;

    RAISE NOTICE 'PASS 1: Create student';
END $$;

-- Test 2: Read student information
DO $$
BEGIN
    IF NOT EXISTS (
        SELECT 1 FROM students
        WHERE student_number = 'TEST001'
        AND first_name = 'Test'
        AND last_name = 'Student'
        AND email = 'test001@example.com'
        AND department = 'Computer Engineering'
    ) THEN
        RAISE EXCEPTION 'Test 2 failed';
    END IF;

    RAISE NOTICE 'PASS 2: Read student';
END $$;

-- Test 3: Update department
UPDATE students
SET department = 'Software Engineering'
WHERE student_number = 'TEST001';

DO $$
BEGIN
    IF NOT EXISTS (
        SELECT 1 FROM students
        WHERE student_number = 'TEST001'
        AND department = 'Software Engineering'
    ) THEN
        RAISE EXCEPTION 'Test 3 failed';
    END IF;

    RAISE NOTICE 'PASS 3: Update department';
END $$;

-- Test 4: Update email
UPDATE students
SET email = 'updated001@example.com'
WHERE student_number = 'TEST001';

DO $$
BEGIN
    IF NOT EXISTS (
        SELECT 1 FROM students
        WHERE student_number = 'TEST001'
        AND email = 'updated001@example.com'
    ) THEN
        RAISE EXCEPTION 'Test 4 failed';
    END IF;

    RAISE NOTICE 'PASS 4: Update email';
END $$;

-- Test 5: Reject duplicate student number
DO $$
BEGIN
    INSERT INTO students
    (student_number, first_name, last_name, email, department)
    VALUES
    ('TEST001', 'Duplicate', 'Student',
     'duplicate001@example.com', 'Engineering');

    RAISE EXCEPTION 'Test 5 failed';

EXCEPTION
    WHEN unique_violation THEN
        RAISE NOTICE 'PASS 5: Duplicate student number rejected';
END $$;

-- Test 6: Reject duplicate email
DO $$
BEGIN
    INSERT INTO students
    (student_number, first_name, last_name, email, department)
    VALUES
    ('TEST002', 'Duplicate', 'Email',
     'updated001@example.com', 'Engineering');

    RAISE EXCEPTION 'Test 6 failed';

EXCEPTION
    WHEN unique_violation THEN
        RAISE NOTICE 'PASS 6: Duplicate email rejected';
END $$;

-- Test 7: Reject missing required information
DO $$
BEGIN
    INSERT INTO students
    (student_number, first_name, last_name, email, department)
    VALUES
    ('TEST003', NULL, 'Student',
     'test003@example.com', 'Engineering');

    RAISE EXCEPTION 'Test 7 failed';

EXCEPTION
    WHEN not_null_violation THEN
        RAISE NOTICE 'PASS 7: Missing required information rejected';
END $$;

-- Test 8: Delete student
DELETE FROM students
WHERE student_number = 'TEST001';

DO $$
BEGIN
    IF EXISTS (
        SELECT 1 FROM students
        WHERE student_number = 'TEST001'
    ) THEN
        RAISE EXCEPTION 'Test 8 failed';
    END IF;

    RAISE NOTICE 'PASS 8: Delete student';
END $$;

ROLLBACK;

\echo All 8 database integration tests passed!
