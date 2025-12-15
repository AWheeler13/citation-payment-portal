-- Sample data for Parking Citation Management System
-- Run after schema.sql to populate with test data

-- Sample Vehicles (safe to run multiple times - will skip duplicates)
INSERT OR IGNORE INTO vehicles (license_plate, state, make, model, color, owner_name, owner_email, owner_phone)
VALUES
    ('ABC1234', 'FL', 'Toyota', 'Camry', 'Silver', 'John Smith', 'john.smith@email.com', '407-555-0101'),
    ('XYZ5678', 'FL', 'Honda', 'Civic', 'Blue', 'Sarah Johnson', 'sarah.j@email.com', '407-555-0102'),
    ('DEF9012', 'FL', 'Ford', 'F-150', 'Black', 'Michael Brown', 'mbrown@email.com', '407-555-0103'),
    ('GHI3456', 'FL', 'Tesla', 'Model 3', 'White', 'Emily Davis', 'emily.davis@email.com', '407-555-0104'),
    ('JKL7890', 'FL', 'Chevrolet', 'Malibu', 'Red', 'Robert Wilson', 'rwilson@email.com', '407-555-0105'),
    ('MNO2345', 'FL', 'Nissan', 'Altima', 'Gray', 'Jessica Martinez', 'jmart@email.com', '407-555-0106'),
    ('PQR6789', 'FL', 'BMW', '3 Series', 'Black', 'David Anderson', 'd.anderson@email.com', '407-555-0107'),
    ('STU0123', 'FL', 'Mercedes', 'C-Class', 'Silver', 'Lisa Thompson', 'lthompson@email.com', '407-555-0108'),
    ('VWX4567', 'FL', 'Audi', 'A4', 'Blue', 'James Garcia', 'jgarcia@email.com', '407-555-0109'),
    ('YZA8901', 'FL', 'Hyundai', 'Sonata', 'White', 'Maria Rodriguez', 'm.rodriguez@email.com', '407-555-0110');

-- Sample Citations (safe to run multiple times - will skip duplicates)
INSERT OR IGNORE INTO citations (citation_number, vehicle_id, violation_type, violation_date, location, fine_amount, status, officer_badge, notes)
VALUES
    ('PCM-2025-001', 1, 'EXPIRED_METER', '2025-01-15 09:30:00', '123 Main St', 35.00, 'OUTSTANDING', 'BADGE-1001', 'Meter expired 45 minutes'),
    ('PCM-2025-002', 2, 'NO_PARKING_ZONE', '2025-01-16 14:15:00', '456 Oak Ave', 75.00, 'PAID', 'BADGE-1002', 'Posted no parking zone'),
    ('PCM-2025-003', 3, 'FIRE_HYDRANT', '2025-01-17 08:00:00', '789 Elm St', 100.00, 'OUTSTANDING', 'BADGE-1003', 'Within 15 feet of hydrant'),
    ('PCM-2025-004', 4, 'HANDICAP_VIOLATION', '2025-01-18 11:45:00', '321 Pine Rd', 150.00, 'UNDER_APPEAL', 'BADGE-1004', 'No valid placard displayed'),
    ('PCM-2025-005', 5, 'EXPIRED_METER', '2025-01-19 16:20:00', '654 Maple Dr', 35.00, 'PAID', 'BADGE-1005', 'Meter expired 1 hour'),
    ('PCM-2025-006', 1, 'STREET_CLEANING', '2025-01-20 07:30:00', '987 Cedar Ln', 50.00, 'OUTSTANDING', 'BADGE-1006', 'Posted street cleaning hours'),
    ('PCM-2025-007', 6, 'DOUBLE_PARKING', '2025-01-21 12:00:00', '147 Birch Blvd', 125.00, 'OUTSTANDING', 'BADGE-1007', 'Blocking traffic lane'),
    ('PCM-2025-008', 7, 'EXPIRED_METER', '2025-01-22 10:15:00', '258 Walnut Way', 35.00, 'PAID', 'BADGE-1008', 'Meter expired 30 minutes'),
    ('PCM-2025-009', 8, 'NO_PARKING_ZONE', '2025-01-23 15:45:00', '369 Spruce St', 75.00, 'OUTSTANDING', 'BADGE-1009', 'Loading zone violation'),
    ('PCM-2025-010', 9, 'OVERTIME_PARKING', '2025-01-24 13:30:00', '741 Ash Ave', 45.00, 'OUTSTANDING', 'BADGE-1010', '2-hour limit exceeded'),
    ('PCM-2025-011', 2, 'EXPIRED_METER', '2025-01-25 09:00:00', '852 Palm Dr', 35.00, 'OUTSTANDING', 'BADGE-1001', 'Meter expired 20 minutes'),
    ('PCM-2025-012', 10, 'FIRE_HYDRANT', '2025-01-26 14:30:00', '963 Cherry Ln', 100.00, 'VOID', 'BADGE-1002', 'Citation issued in error - hydrant not visible');

-- Sample Payments (for PAID citations - safe to run multiple times)
INSERT OR IGNORE INTO payments (citation_id, payment_date, payment_amount, payment_method, transaction_id)
VALUES
    (2, '2025-01-20 10:30:00', 75.00, 'CREDIT_CARD', 'CC-20250120-001'),
    (5, '2025-01-25 15:45:00', 35.00, 'DEBIT_CARD', 'DC-20250125-002'),
    (8, '2025-01-28 11:20:00', 35.00, 'CREDIT_CARD', 'CC-20250128-003');

-- Sample Appeals (delete existing sample appeals first to avoid duplicates)
DELETE FROM appeals WHERE citation_id IN (3, 4, 7);

INSERT INTO appeals (citation_id, appeal_date, reason, status, reviewed_by, review_date, review_notes)
VALUES
    (4, '2025-01-22 09:00:00', 'I have a valid handicap placard. It was displayed but may have fallen. I can provide proof of valid placard registration.', 'PENDING', NULL, NULL, NULL),
    (3, '2025-01-19 16:30:00', 'The hydrant was not visible due to overgrown bushes. This is a public safety issue that should be addressed. I have photos showing the obstruction.', 'APPROVED', 'ADMIN001', '2025-01-23 14:00:00', 'Appeal approved. Citation voided. Public Works notified to trim vegetation.'),
    (7, '2025-01-24 08:15:00', 'I was making an emergency delivery for a medical patient. I have delivery documentation available.', 'DENIED', 'ADMIN001', '2025-01-26 10:30:00', 'While we appreciate the situation, proper emergency parking procedures were not followed. Fine reduced to $62.50.');

-- Update citation status for approved appeal
UPDATE citations SET status = 'VOID' WHERE citation_id = 3;

-- Update citation status for appeal with reduced fine
UPDATE citations SET fine_amount = 62.50 WHERE citation_id = 7;
