# Verification script for the Parking Citation Portal Frontend

Write-Host "====================================" -ForegroundColor Cyan
Write-Host "Frontend Verification Checklist" -ForegroundColor Cyan
Write-Host "====================================" -ForegroundColor Cyan
Write-Host ""

$errors = 0

# Check Node.js
Write-Host "Checking Node.js..." -NoNewline
try {
    $nodeVersion = node --version
    Write-Host " OK ($nodeVersion)" -ForegroundColor Green
} catch {
    Write-Host " MISSING" -ForegroundColor Red
    $errors++
}

# Check npm
Write-Host "Checking npm..." -NoNewline
try {
    $npmVersion = npm --version
    Write-Host " OK ($npmVersion)" -ForegroundColor Green
} catch {
    Write-Host " MISSING" -ForegroundColor Red
    $errors++
}

# Check required files
$requiredFiles = @(
    "package.json",
    "tsconfig.json",
    "vite.config.ts",
    "tailwind.config.js",
    "index.html",
    "src/main.tsx",
    "src/App.tsx",
    "src/index.css",
    "src/components/Header.tsx",
    "src/components/Login.tsx",
    "src/pages/SearchCitations.tsx",
    "src/pages/AllCitations.tsx",
    "src/pages/Appeals.tsx",
    "src/pages/Reports.tsx",
    "src/services/api.ts",
    "src/types/index.ts"
)

Write-Host ""
Write-Host "Checking required files..." -ForegroundColor Yellow

foreach ($file in $requiredFiles) {
    Write-Host "  $file..." -NoNewline
    if (Test-Path $file) {
        Write-Host " OK" -ForegroundColor Green
    } else {
        Write-Host " MISSING" -ForegroundColor Red
        $errors++
    }
}

# Check if node_modules exists
Write-Host ""
Write-Host "Checking node_modules..." -NoNewline
if (Test-Path "node_modules") {
    Write-Host " OK" -ForegroundColor Green
} else {
    Write-Host " NOT INSTALLED (run npm install)" -ForegroundColor Yellow
}

# Summary
Write-Host ""
Write-Host "====================================" -ForegroundColor Cyan
if ($errors -eq 0) {
    Write-Host "Verification PASSED!" -ForegroundColor Green
    Write-Host "====================================" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "You can now run:" -ForegroundColor Cyan
    Write-Host "  npm install  (if not done yet)" -ForegroundColor White
    Write-Host "  npm run dev  (to start the dev server)" -ForegroundColor White
} else {
    Write-Host "Verification FAILED with $errors errors" -ForegroundColor Red
    Write-Host "====================================" -ForegroundColor Cyan
    Write-Host ""
    Write-Host "Please check the missing items above" -ForegroundColor Yellow
}
Write-Host ""
