BEGIN;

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
        RAISE EXCEPTION 'CREATE test failed';
    END IF;

    RAISE NOTICE 'CREATE and READ tests passed';
END $$;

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
        RAISE EXCEPTION 'UPDATE test failed';
    END IF;

    RAISE NOTICE 'UPDATE test passed';
END $$;

DELETE FROM students
WHERE student_number = 'TEST001';

DO $$
BEGIN
    IF EXISTS (
        SELECT 1 FROM students
        WHERE student_number = 'TEST001'
    ) THEN
        RAISE EXCEPTION 'DELETE test failed';
    END IF;

    RAISE NOTICE 'DELETE test passed';
END $$;

ROLLBACK;
