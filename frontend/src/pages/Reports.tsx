import { useState, useEffect } from 'react';
import { TrendingUp, AlertCircle, RefreshCw, DollarSign, FileText } from 'lucide-react';
import { api } from '../services/api';
import type { RevenueReport, ViolationCount } from '../types';

export function Reports() {
  const [revenue, setRevenue] = useState<RevenueReport | null>(null);
  const [violations, setViolations] = useState<ViolationCount[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState('');

  const loadReports = async () => {
    setLoading(true);
    setError('');

    try {
      const [revenueResponse, violationsResponse] = await Promise.all([
        api.getRevenueReport(),
        api.getViolationReport(),
      ]);

      if (revenueResponse.success && revenueResponse.data) {
        setRevenue(revenueResponse.data);
      } else {
        setError(revenueResponse.error || 'Failed to load revenue report');
      }

      if (violationsResponse.success && violationsResponse.data) {
        setViolations(violationsResponse.data);
      } else {
        setError(violationsResponse.error || 'Failed to load violation report');
      }
    } catch (err) {
      setError('An error occurred while loading reports');
    } finally {
      setLoading(false);
    }
  };

  useEffect(() => {
    loadReports();
  }, []);

  const formatCurrency = (amount: number) => {
    return `$${amount.toLocaleString('en-US', { minimumFractionDigits: 2, maximumFractionDigits: 2 })}`;
  };

  return (
    <div className="max-w-7xl mx-auto p-6">
      <div className="bg-white rounded-lg shadow-lg p-8">
        <div className="flex items-center justify-between mb-6">
          <h1 className="text-3xl font-bold text-gray-800 flex items-center gap-3">
            <TrendingUp className="w-8 h-8" />
            Reports & Analytics
          </h1>
          <button
            onClick={loadReports}
            disabled={loading}
            className="px-4 py-2 bg-blue-600 text-white rounded-lg font-semibold hover:bg-blue-700 disabled:opacity-50 flex items-center gap-2"
          >
            <RefreshCw className={`w-4 h-4 ${loading ? 'animate-spin' : ''}`} />
            Refresh
          </button>
        </div>

        {error && (
          <div className="bg-red-50 border border-red-200 text-red-700 px-4 py-3 rounded-lg mb-6 flex items-center gap-2">
            <AlertCircle className="w-5 h-5" />
            {error}
          </div>
        )}

        {loading ? (
          <div className="text-center py-12">
            <RefreshCw className="w-8 h-8 animate-spin mx-auto text-blue-600 mb-4" />
            <p className="text-gray-600">Loading reports...</p>
          </div>
        ) : (
          <div className="space-y-8">
            {/* Revenue Report */}
            {revenue && (
              <div>
                <h2 className="text-2xl font-bold text-gray-800 mb-4 flex items-center gap-2">
                  <DollarSign className="w-6 h-6" />
                  Financial Summary
                </h2>
                <div className="grid md:grid-cols-3 gap-6">
                  <div className="bg-green-50 border border-green-200 rounded-lg p-6">
                    <div className="text-sm text-green-700 font-semibold mb-2">
                      Total Revenue
                    </div>
                    <div className="text-3xl font-bold text-green-800">
                      {formatCurrency(revenue.totalRevenue)}
                    </div>
                  </div>
                  <div className="bg-red-50 border border-red-200 rounded-lg p-6">
                    <div className="text-sm text-red-700 font-semibold mb-2">
                      Outstanding Amount
                    </div>
                    <div className="text-3xl font-bold text-red-800">
                      {formatCurrency(revenue.outstandingAmount)}
                    </div>
                  </div>
                  <div className="bg-blue-50 border border-blue-200 rounded-lg p-6">
                    <div className="text-sm text-blue-700 font-semibold mb-2">
                      Outstanding Citations
                    </div>
                    <div className="text-3xl font-bold text-blue-800">
                      {revenue.outstandingCount}
                    </div>
                  </div>
                </div>
              </div>
            )}

            {/* Violation Breakdown */}
            {violations.length > 0 && (
              <div>
                <h2 className="text-2xl font-bold text-gray-800 mb-4 flex items-center gap-2">
                  <FileText className="w-6 h-6" />
                  Violation Type Breakdown
                </h2>
                <div className="bg-gray-50 rounded-lg p-6">
                  <div className="space-y-4">
                    {violations.map((violation, index) => {
                      const totalViolations = violations.reduce((sum, v) => sum + v.count, 0);
                      const percentage = ((violation.count / totalViolations) * 100).toFixed(1);

                      return (
                        <div key={index}>
                          <div className="flex justify-between mb-2">
                            <span className="font-semibold text-gray-700">
                              {violation.violationType}
                            </span>
                            <span className="text-gray-600">
                              {violation.count} ({percentage}%)
                            </span>
                          </div>
                          <div className="w-full bg-gray-200 rounded-full h-3">
                            <div
                              className="bg-blue-600 h-3 rounded-full transition-all duration-500"
                              style={{ width: `${percentage}%` }}
                            />
                          </div>
                        </div>
                      );
                    })}
                  </div>
                  <div className="mt-6 pt-6 border-t border-gray-300">
                    <div className="flex justify-between font-bold text-gray-800">
                      <span>Total Citations</span>
                      <span>{violations.reduce((sum, v) => sum + v.count, 0)}</span>
                    </div>
                  </div>
                </div>
              </div>
            )}
          </div>
        )}
      </div>
    </div>
  );
}
