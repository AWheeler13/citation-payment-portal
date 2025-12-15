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
  createdAt: string | null;
  // Vehicle info (populated from search endpoints)
  licensePlate?: string;
  vehicleMake?: string;
  vehicleModel?: string;
  vehicleColor?: string;
  // Legacy computed properties for display
  id?: string;
  date?: string;
  amount?: number;
  lateFee?: number;
  dueDate?: string;
}

export interface Payment {
  id: string;
  citationId: string;
  amount: number;
  date: string;
  method: string;
  confirmationNumber: string;
}

export interface Appeal {
  appealId: number;
  citationId: number;
  reason: string;
  appealDate: string;
  status: string;
  reviewedBy: string;
  reviewDate: string | null;
  reviewNotes: string;
  // Legacy fields for compatibility
  id?: string;
  description?: string;
  submittedDate?: string;
  reviewedDate?: string;
}

export interface FinancialSummary {
  totalRevenue?: number;
  totalPaid?: number;
  totalPending?: number;
  totalOverdue?: number;
  paymentsCount?: number;
  averagePayment?: number;
  outstandingAmount?: number;
  outstandingCount?: number;
}

export interface ViolationBreakdown {
  violationType: string;
  count: number;
  totalAmount: number;
}

export interface HealthStatus {
  status: 'healthy' | 'degraded' | 'down';
  timestamp: string;
  services: {
    database: boolean;
    paymentGateway: boolean;
    notifications: boolean;
  };
}
