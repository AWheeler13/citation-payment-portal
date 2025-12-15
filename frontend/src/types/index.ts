export interface Citation {
  citationId: number;
  citationNumber: string;
  vehicleId: number;
  violationType: string;
  violationDate: string;
  location: string;
  fineAmount: number;
  totalDue: number;
  status: string;
  isOverdue: boolean;
  officerBadge: string;
  notes: string;
  createdAt: string;
}

export interface Vehicle {
  vehicleId: number;
  licensePlate: string;
  state: string;
  make: string;
  model: string;
  color: string;
  ownerName: string;
  ownerEmail: string;
  ownerPhone: string;
  createdAt: string;
}

export interface CitationDetail {
  citation: Citation;
  vehicle: Vehicle;
}

export interface Payment {
  paymentId: number;
  citationId: number;
  amount: number;
  paymentDate: string;
  method: string;
  transactionId: string;
}

export interface Appeal {
  appealId: number;
  citationId: number;
  appealDate: string;
  reason: string;
  status: string;
  reviewedBy: string;
  reviewDate: string | null;
  reviewNotes: string;
}

export interface Admin {
  adminId: number;
  employeeId: string;
  fullName: string;
  role: string;
}

export interface ApiResponse<T> {
  success: boolean;
  data?: T;
  error?: string;
  code?: string;
}

export interface RevenueReport {
  totalRevenue: number;
  outstandingAmount: number;
  outstandingCount: number;
}

export interface ViolationCount {
  violationType: string;
  count: number;
}
