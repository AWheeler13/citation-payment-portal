import type { Citation, Payment, Appeal, FinancialSummary, ViolationBreakdown, HealthStatus } from '../types';

const API_BASE_URL = '/api';

// Citations API
export const citationsAPI = {
  getAll: async (): Promise<Citation[]> => {
    const response = await fetch(`${API_BASE_URL}/citations`);
    if (!response.ok) throw new Error('Failed to fetch citations');
    const json = await response.json();
    return json.data || json;
  },

  searchByPlate: async (plate: string): Promise<Citation[]> => {
    const response = await fetch(`${API_BASE_URL}/citations/plate/${encodeURIComponent(plate)}`);
    if (!response.ok) throw new Error('Failed to search by plate');
    const json = await response.json();
    const data = json.data || json;
    // Backend returns array of {citation: {...}, vehicle: {...}} - merge them
    return data.map((item: any) => ({
      ...item.citation,
      licensePlate: item.vehicle?.licensePlate,
      vehicleMake: item.vehicle?.make,
      vehicleModel: item.vehicle?.model,
      vehicleColor: item.vehicle?.color,
    }));
  },

  searchByNumber: async (number: string): Promise<Citation | null> => {
    const response = await fetch(`${API_BASE_URL}/citations/number/${encodeURIComponent(number)}`);
    if (!response.ok) {
      if (response.status === 404) return null;
      throw new Error('Failed to search by number');
    }
    const json = await response.json();
    const data = json.data || json;
    // Merge citation and vehicle data
    return {
      ...data.citation,
      licensePlate: data.vehicle?.licensePlate,
      vehicleMake: data.vehicle?.make,
      vehicleModel: data.vehicle?.model,
      vehicleColor: data.vehicle?.color,
    };
  },

  getOverdue: async (): Promise<Citation[]> => {
    const response = await fetch(`${API_BASE_URL}/citations`);
    if (!response.ok) throw new Error('Failed to fetch citations');
    const json = await response.json();
    const citations: Citation[] = json.data || json;
    return citations.filter(c => c.status === 'UNPAID' && c.isOverdue);
  },
};

// Payments API
export const paymentsAPI = {
  processPayment: async (citationId: string, paymentMethod: string): Promise<Payment> => {
    const response = await fetch(`${API_BASE_URL}/payments`, {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json',
      },
      body: JSON.stringify({
        citationId,
        paymentMethod,
      }),
    });

    if (!response.ok) throw new Error('Payment processing failed');
    return response.json();
  },

  calculateTotalDue: async (citationIds: string[]): Promise<number> => {
    const citations = await citationsAPI.getAll();
    return citationIds.reduce((total, id) => {
      const citation = citations.find(c => c.id === id);
      if (citation && citation.status !== 'paid') {
        return total + citation.amount + citation.lateFee;
      }
      return total;
    }, 0);
  },
};

// Appeals API
export const appealsAPI = {
  submit: async (appeal: Omit<Appeal, 'id' | 'submittedDate' | 'status'>): Promise<Appeal> => {
    const response = await fetch(`${API_BASE_URL}/appeals`, {
      method: 'POST',
      headers: {
        'Content-Type': 'application/json',
      },
      body: JSON.stringify(appeal),
    });

    if (!response.ok) throw new Error('Failed to submit appeal');
    return response.json();
  },

  getPending: async (): Promise<Appeal[]> => {
    const response = await fetch(`${API_BASE_URL}/appeals/pending`);
    if (!response.ok) throw new Error('Failed to fetch pending appeals');
    const json = await response.json();
    return json.data || json;
  },

  getAll: async (): Promise<Appeal[]> => {
    const response = await fetch(`${API_BASE_URL}/appeals/pending`);
    if (!response.ok) throw new Error('Failed to fetch all appeals');
    const json = await response.json();
    return json.data || json;
  },

  approve: async (appealId: string): Promise<Appeal> => {
    const response = await fetch(`${API_BASE_URL}/appeals/${appealId}/approve`, {
      method: 'PUT',
    });

    if (!response.ok) throw new Error('Failed to approve appeal');
    return response.json();
  },

  deny: async (appealId: string): Promise<Appeal> => {
    const response = await fetch(`${API_BASE_URL}/appeals/${appealId}/deny`, {
      method: 'PUT',
    });

    if (!response.ok) throw new Error('Failed to deny appeal');
    return response.json();
  },
};

// Reports API
export const reportsAPI = {
  getFinancialSummary: async (): Promise<FinancialSummary> => {
    const response = await fetch(`${API_BASE_URL}/reports/revenue`);
    if (!response.ok) throw new Error('Failed to fetch financial summary');
    const json = await response.json();
    return json.data || json;
  },

  getViolationBreakdown: async (): Promise<ViolationBreakdown[]> => {
    const response = await fetch(`${API_BASE_URL}/reports/violations`);
    if (!response.ok) throw new Error('Failed to fetch violation breakdown');
    const json = await response.json();
    return json.data || json;
  },
};

// Health Check API
export const healthAPI = {
  checkStatus: async (): Promise<HealthStatus> => {
    try {
      const response = await fetch(`${API_BASE_URL}/health`);
      if (!response.ok) throw new Error('Health check failed');
      return response.json();
    } catch (error) {
      return {
        status: 'down',
        timestamp: new Date().toISOString(),
        services: {
          database: false,
          paymentGateway: false,
          notifications: false,
        },
      };
    }
  },
};
