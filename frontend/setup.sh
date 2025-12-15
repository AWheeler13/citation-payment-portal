#!/bin/bash
# Setup script for the Parking Citation Portal Frontend

echo "===================================="
echo "Parking Citation Portal - Frontend"
echo "===================================="
echo ""

# Check if Node.js is installed
if ! command -v node &> /dev/null
then
    echo "Error: Node.js is not installed"
    echo "Please install Node.js 18 or higher from https://nodejs.org/"
    exit 1
fi

echo "Node.js version: $(node --version)"
echo "npm version: $(npm --version)"
echo ""

# Install dependencies
echo "Installing dependencies..."
npm install

if [ $? -eq 0 ]; then
    echo ""
    echo "===================================="
    echo "Setup completed successfully!"
    echo "===================================="
    echo ""
    echo "To start the development server, run:"
    echo "  npm run dev"
    echo ""
    echo "The app will be available at http://localhost:3000"
    echo ""
    echo "Make sure the backend API is running at http://localhost:8080"
    echo ""
else
    echo ""
    echo "Error: Installation failed"
    exit 1
fi
