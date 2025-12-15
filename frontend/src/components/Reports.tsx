import { useState, useEffect } from 'react';
import { DollarSign, TrendingUp, AlertCircle, CheckCircle, BarChart3 } from 'lucide-react';
import { BarChart, Bar, PieChart, Pie, Cell, XAxis, YAxis, CartesianGrid, Tooltip, Legend, ResponsiveContainer } from 'recharts';
import { reportsAPI } from '../services/api';
import type { FinancialSummary, ViolationBreakdown } from '../types';

export function Reports() {
  const [financialSummary, setFinancialSummary] = useState<FinancialSummary | null>(null);
  const [violationBreakdown, setViolationBreakdown] = useState<ViolationBreakdown[]>([]);
  const [loading, setLoading] = useState(true);

  useEffect(() => {
    loadReports();
  }, []);

  const loadReports = async () => {
    setLoading(true);
    try {
      const [financial, violations] = await Promise.all([
        reportsAPI.getFinancialSummary(),
        reportsAPI.getViolationBreakdown(),
      ]);
      setFinancialSummary(financial);
      setViolationBreakdown(violations);
    } catch (error) {
      console.error('Failed to load reports:', error);
    } finally {
      setLoading(false);
    }
  };

  const COLORS = ['#3b82f6', '#10b981', '#f59e0b', '#ef4444', '#8b5cf6'];

  if (loading) {
    return (
      <div className="max-w-7xl mx-auto text-center py-12">
        <div className="inline-block animate-spin rounded-full h-8 w-8 border-b-2 border-blue-600"></div>
        <p className="mt-4 text-gray-600">Loading reports...</p>
      </div>
    );
  }

  if (!financialSummary) return null;

  // Provide default values for all fields
  const totalRevenue = financialSummary.totalRevenue ?? 0;
  const totalPaid = financialSummary.totalPaid ?? 0;
  const totalPending = financialSummary.totalPending ?? (financialSummary.outstandingAmount ?? 0);
  const totalOverdue = financialSummary.totalOverdue ?? 0;
  const paymentsCount = financialSummary.paymentsCount ?? 0;
  const averagePayment = financialSummary.averagePayment ?? 0;

  return (
    <div className="max-w-7xl mx-auto">
      <div className="mb-6">
        <h2 className="text-gray-900">Financial Reports & Analytics</h2>
        <p className="text-gray-600 mt-1">
          Overview of citation payments and violation statistics
        </p>
      </div>

      {/* Financial Summary Cards */}
      <div className="grid grid-cols-1 md:grid-cols-2 lg:grid-cols-4 gap-6 mb-8">
        <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-6">
          <div className="flex items-center justify-between mb-4">
            <div className="bg-blue-100 p-3 rounded-lg">
              <DollarSign className="w-6 h-6 text-blue-600" />
            </div>
          </div>
          <div className="text-gray-600 mb-1">Total Revenue</div>
          <div className="text-gray-900">
            ${totalRevenue.toFixed(2)}
          </div>
        </div>

        <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-6">
          <div className="flex items-center justify-between mb-4">
            <div className="bg-green-100 p-3 rounded-lg">
              <CheckCircle className="w-6 h-6 text-green-600" />
            </div>
          </div>
          <div className="text-gray-600 mb-1">Total Paid</div>
          <div className="text-gray-900">
            ${totalPaid.toFixed(2)}
          </div>
        </div>

        <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-6">
          <div className="flex items-center justify-between mb-4">
            <div className="bg-yellow-100 p-3 rounded-lg">
              <TrendingUp className="w-6 h-6 text-yellow-600" />
            </div>
          </div>
          <div className="text-gray-600 mb-1">Total Pending</div>
          <div className="text-gray-900">
            ${totalPending.toFixed(2)}
          </div>
        </div>

        <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-6">
          <div className="flex items-center justify-between mb-4">
            <div className="bg-red-100 p-3 rounded-lg">
              <AlertCircle className="w-6 h-6 text-red-600" />
            </div>
          </div>
          <div className="text-gray-600 mb-1">Total Overdue</div>
          <div className="text-gray-900">
            ${totalOverdue.toFixed(2)}
          </div>
        </div>
      </div>

      {/* Additional Stats */}
      <div className="grid grid-cols-1 md:grid-cols-2 gap-6 mb-8">
        <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-6">
          <div className="flex items-center gap-3 mb-4">
            <BarChart3 className="w-6 h-6 text-blue-600" />
            <h3 className="text-gray-900">Payment Statistics</h3>
          </div>
          <div className="space-y-3">
            <div className="flex justify-between">
              <span className="text-gray-600">Total Payments Processed</span>
              <span className="text-gray-900">{paymentsCount}</span>
            </div>
            <div className="flex justify-between">
              <span className="text-gray-600">Average Payment Amount</span>
              <span className="text-gray-900">
                ${averagePayment.toFixed(2)}
              </span>
            </div>
            <div className="flex justify-between">
              <span className="text-gray-600">Collection Rate</span>
              <span className="text-gray-900">
                {totalRevenue > 0 ? ((totalPaid / totalRevenue) * 100).toFixed(1) : '0.0'}%
              </span>
            </div>
          </div>
        </div>

        <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-6">
          <div className="flex items-center gap-3 mb-4">
            <TrendingUp className="w-6 h-6 text-green-600" />
            <h3 className="text-gray-900">Revenue Breakdown</h3>
          </div>
          <div className="space-y-2">
            <div className="flex items-center gap-3">
              <div className="flex-1 bg-gray-200 rounded-full h-2">
                <div
                  className="bg-green-600 h-2 rounded-full"
                  style={{
                    width: totalRevenue > 0 ? `${(totalPaid / totalRevenue) * 100}%` : '0%',
                  }}
                />
              </div>
              <span className="text-gray-600 w-16 text-right">
                {totalRevenue > 0 ? ((totalPaid / totalRevenue) * 100).toFixed(0) : '0'}%
              </span>
            </div>
            <div className="text-sm text-gray-600">Paid</div>

            <div className="flex items-center gap-3 mt-3">
              <div className="flex-1 bg-gray-200 rounded-full h-2">
                <div
                  className="bg-yellow-600 h-2 rounded-full"
                  style={{
                    width: totalRevenue > 0 ? `${(totalPending / totalRevenue) * 100}%` : '0%',
                  }}
                />
              </div>
              <span className="text-gray-600 w-16 text-right">
                {totalRevenue > 0 ? ((totalPending / totalRevenue) * 100).toFixed(0) : '0'}%
              </span>
            </div>
            <div className="text-sm text-gray-600">Pending</div>

            <div className="flex items-center gap-3 mt-3">
              <div className="flex-1 bg-gray-200 rounded-full h-2">
                <div
                  className="bg-red-600 h-2 rounded-full"
                  style={{
                    width: totalRevenue > 0 ? `${(totalOverdue / totalRevenue) * 100}%` : '0%',
                  }}
                />
              </div>
              <span className="text-gray-600 w-16 text-right">
                {totalRevenue > 0 ? ((totalOverdue / totalRevenue) * 100).toFixed(0) : '0'}%
              </span>
            </div>
            <div className="text-sm text-gray-600">Overdue</div>
          </div>
        </div>
      </div>

      {/* Charts */}
      <div className="grid grid-cols-1 lg:grid-cols-2 gap-6">
        <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-6">
          <h3 className="text-gray-900 mb-6">Violations by Type</h3>
          <ResponsiveContainer width="100%" height={300}>
            <BarChart data={violationBreakdown}>
              <CartesianGrid strokeDasharray="3 3" />
              <XAxis dataKey="violationType" />
              <YAxis />
              <Tooltip />
              <Legend />
              <Bar dataKey="count" fill="#3b82f6" name="Count" />
            </BarChart>
          </ResponsiveContainer>
        </div>

        <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-6">
          <h3 className="text-gray-900 mb-6">Revenue by Violation Type</h3>
          <ResponsiveContainer width="100%" height={300}>
            <PieChart>
              <Pie
                data={violationBreakdown}
                dataKey="totalAmount"
                nameKey="violationType"
                cx="50%"
                cy="50%"
                outerRadius={100}
                label={(entry) => `$${entry.totalAmount.toFixed(0)}`}
              >
                {violationBreakdown.map((entry, index) => (
                  <Cell key={`cell-${index}`} fill={COLORS[index % COLORS.length]} />
                ))}
              </Pie>
              <Tooltip />
              <Legend />
            </PieChart>
          </ResponsiveContainer>
        </div>
      </div>

      {/* Violation Breakdown Table */}
      <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-6 mt-6">
        <h3 className="text-gray-900 mb-6">Detailed Violation Breakdown</h3>
        <div className="overflow-x-auto">
          <table className="w-full">
            <thead>
              <tr className="border-b border-gray-200">
                <th className="text-left py-3 px-4 text-gray-700">Violation Type</th>
                <th className="text-right py-3 px-4 text-gray-700">Count</th>
                <th className="text-right py-3 px-4 text-gray-700">Total Amount</th>
                <th className="text-right py-3 px-4 text-gray-700">Average Fine</th>
              </tr>
            </thead>
            <tbody>
              {violationBreakdown.map((violation, index) => (
                <tr key={index} className="border-b border-gray-100">
                  <td className="py-3 px-4 text-gray-900">{violation.violationType}</td>
                  <td className="py-3 px-4 text-right text-gray-900">{violation.count}</td>
                  <td className="py-3 px-4 text-right text-gray-900">
                    ${violation.totalAmount.toFixed(2)}
                  </td>
                  <td className="py-3 px-4 text-right text-gray-900">
                    ${(violation.totalAmount / violation.count).toFixed(2)}
                  </td>
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      </div>
    </div>
  );
}
