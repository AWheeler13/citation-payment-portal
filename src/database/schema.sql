-- Parking Citation Management System Database Schema
-- SQLite3 Database

-- Drop existing tables and views if they exist
DROP VIEW IF EXISTS citation_details;
DROP TABLE IF EXISTS appeals;
DROP TABLE IF EXISTS payments;
DROP TABLE IF EXISTS citations;
DROP TABLE IF EXISTS vehicles;
DROP TABLE IF EXISTS administrators;

-- Administrators table
CREATE TABLE administrators (
    admin_id INTEGER PRIMARY KEY AUTOINCREMENT,
    employee_id VARCHAR(20) UNIQUE NOT NULL,
    password_hash VARCHAR(255) NOT NULL,
    full_name VARCHAR(100) NOT NULL,
    email VARCHAR(100),
    role VARCHAR(50) DEFAULT 'ADMIN',
    is_active BOOLEAN DEFAULT 1,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    last_login TIMESTAMP
);

-- Insert default administrator (Employee ID: ADMIN001, Password: admin123)
-- Note: In production, use proper password hashing (bcrypt, argon2, etc.)
INSERT INTO administrators (employee_id, password_hash, full_name, email, role)
VALUES ('ADMIN001', 'admin123', 'System Administrator', 'admin@placeholder.gov', 'ADMIN');

-- Vehicles table
CREATE TABLE vehicles (
    vehicle_id INTEGER PRIMARY KEY AUTOINCREMENT,
    license_plate VARCHAR(10) UNIQUE NOT NULL,
    state VARCHAR(2) NOT NULL,
    make VARCHAR(50),
    model VARCHAR(50),
    color VARCHAR(20),
    owner_name VARCHAR(100) NOT NULL,
    owner_email VARCHAR(100),
    owner_phone VARCHAR(15),
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP
);

-- Citations table
CREATE TABLE citations (
    citation_id INTEGER PRIMARY KEY AUTOINCREMENT,
    citation_number VARCHAR(20) UNIQUE NOT NULL,
    vehicle_id INTEGER NOT NULL,
    violation_type VARCHAR(50) NOT NULL,
    violation_date TIMESTAMP NOT NULL,
    location VARCHAR(200) NOT NULL,
    fine_amount DECIMAL(10,2) NOT NULL,
    status VARCHAR(20) DEFAULT 'UNPAID',
    officer_badge VARCHAR(20),
    notes TEXT,
    created_at TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    FOREIGN KEY (vehicle_id) REFERENCES vehicles(vehicle_id)
);

-- Payments table
CREATE TABLE payments (
    payment_id INTEGER PRIMARY KEY AUTOINCREMENT,
    citation_id INTEGER NOT NULL,
    payment_amount DECIMAL(10,2) NOT NULL,
    payment_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    payment_method VARCHAR(20),
    transaction_id VARCHAR(50),
    FOREIGN KEY (citation_id) REFERENCES citations(citation_id)
);

-- Appeals table
CREATE TABLE appeals (
    appeal_id INTEGER PRIMARY KEY AUTOINCREMENT,
    citation_id INTEGER NOT NULL,
    appeal_date TIMESTAMP DEFAULT CURRENT_TIMESTAMP,
    reason TEXT NOT NULL,
    status VARCHAR(20) DEFAULT 'PENDING',
    reviewed_by VARCHAR(100),
    review_date TIMESTAMP,
    review_notes TEXT,
    FOREIGN KEY (citation_id) REFERENCES citations(citation_id)
);

-- Create indexes for better query performance
CREATE INDEX idx_license_plate ON vehicles(license_plate);
CREATE INDEX idx_citation_number ON citations(citation_number);
CREATE INDEX idx_citation_status ON citations(status);
CREATE INDEX idx_vehicle_citations ON citations(vehicle_id);
CREATE INDEX idx_appeal_status ON appeals(status);

-- Create view for citation details with vehicle info
CREATE VIEW citation_details AS
SELECT
    c.citation_id,
    c.citation_number,
    c.violation_type,
    c.violation_date,
    c.location,
    c.fine_amount,
    c.status,
    c.officer_badge,
    c.notes,
    v.license_plate,
    v.state,
    v.make,
    v.model,
    v.owner_name,
    v.owner_email,
    v.owner_phone
FROM citations c
JOIN vehicles v ON c.vehicle_id = v.vehicle_id;
