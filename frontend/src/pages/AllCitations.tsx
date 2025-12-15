import { useState, useEffect } from 'react';
import { FileText, AlertCircle, RefreshCw } from 'lucide-react';
import { api } from '../services/api';
import type { Citation } from '../types';

export function AllCitations() {
  const [citations, setCitations] = useState<Citation[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState('');
  const [filter, setFilter] = useState<'all' | 'unpaid' | 'paid' | 'overdue'>('all');

  const loadCitations = async () => {
    setLoading(true);
    setError('');

    try {
      const response = await api.getAllCitations();
      if (response.success && response.data) {
        setCitations(response.data);
      } else {
        setError(response.error || 'Failed to load citations');
      }
    } catch (err) {
      setError('An error occurred while loading citations');
    } finally {
      setLoading(false);
    }
  };

  useEffect(() => {
    loadCitations();
  }, []);

  const formatDate = (dateString: string) => {
    if (!dateString || dateString === 'null') return 'N/A';
    return new Date(dateString).toLocaleDateString();
  };

  const formatCurrency = (amount: number) => {
    return `$${amount.toFixed(2)}`;
  };

  const filteredCitations = citations.filter((citation) => {
    switch (filter) {
      case 'unpaid':
        return citation.status === 'UNPAID';
      case 'paid':
        return citation.status === 'PAID';
      case 'overdue':
        return citation.isOverdue && citation.status === 'UNPAID';
      default:
        return true;
    }
  });

  return (
    <div className="max-w-7xl mx-auto p-6">
      <div className="bg-white rounded-lg shadow-lg p-8">
        <div className="flex items-center justify-between mb-6">
          <h1 className="text-3xl font-bold text-gray-800 flex items-center gap-3">
            <FileText className="w-8 h-8" />
            All Citations
          </h1>
          <button
            onClick={loadCitations}
            disabled={loading}
            className="px-4 py-2 bg-blue-600 text-white rounded-lg font-semibold hover:bg-blue-700 disabled:opacity-50 flex items-center gap-2"
          >
            <RefreshCw className={`w-4 h-4 ${loading ? 'animate-spin' : ''}`} />
            Refresh
          </button>
        </div>

        <div className="flex gap-2 mb-6">
          <button
            onClick={() => setFilter('all')}
            className={`px-4 py-2 rounded-lg font-semibold ${
              filter === 'all'
                ? 'bg-blue-600 text-white'
                : 'bg-gray-100 text-gray-700 hover:bg-gray-200'
            }`}
          >
            All ({citations.length})
          </button>
          <button
            onClick={() => setFilter('unpaid')}
            className={`px-4 py-2 rounded-lg font-semibold ${
              filter === 'unpaid'
                ? 'bg-blue-600 text-white'
                : 'bg-gray-100 text-gray-700 hover:bg-gray-200'
            }`}
          >
            Unpaid ({citations.filter((c) => c.status === 'UNPAID').length})
          </button>
          <button
            onClick={() => setFilter('paid')}
            className={`px-4 py-2 rounded-lg font-semibold ${
              filter === 'paid'
                ? 'bg-blue-600 text-white'
                : 'bg-gray-100 text-gray-700 hover:bg-gray-200'
            }`}
          >
            Paid ({citations.filter((c) => c.status === 'PAID').length})
          </button>
          <button
            onClick={() => setFilter('overdue')}
            className={`px-4 py-2 rounded-lg font-semibold ${
              filter === 'overdue'
                ? 'bg-blue-600 text-white'
                : 'bg-gray-100 text-gray-700 hover:bg-gray-200'
            }`}
          >
            Overdue ({citations.filter((c) => c.isOverdue && c.status === 'UNPAID').length})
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
            <p className="text-gray-600">Loading citations...</p>
          </div>
        ) : (
          <div className="overflow-x-auto">
            <table className="w-full">
              <thead>
                <tr className="border-b border-gray-200">
                  <th className="text-left py-3 px-4 font-semibold text-gray-700">
                    Citation Number
                  </th>
                  <th className="text-left py-3 px-4 font-semibold text-gray-700">
                    Violation Type
                  </th>
                  <th className="text-left py-3 px-4 font-semibold text-gray-700">Date</th>
                  <th className="text-left py-3 px-4 font-semibold text-gray-700">Location</th>
                  <th className="text-left py-3 px-4 font-semibold text-gray-700">Amount</th>
                  <th className="text-left py-3 px-4 font-semibold text-gray-700">Total Due</th>
                  <th className="text-left py-3 px-4 font-semibold text-gray-700">Status</th>
                </tr>
              </thead>
              <tbody>
                {filteredCitations.length === 0 ? (
                  <tr>
                    <td colSpan={7} className="text-center py-12 text-gray-500">
                      No citations found
                    </td>
                  </tr>
                ) : (
                  filteredCitations.map((citation) => (
                    <tr
                      key={citation.citationId}
                      className="border-b border-gray-100 hover:bg-gray-50"
                    >
                      <td className="py-3 px-4 font-mono text-sm">{citation.citationNumber}</td>
                      <td className="py-3 px-4">{citation.violationType}</td>
                      <td className="py-3 px-4">{formatDate(citation.violationDate)}</td>
                      <td className="py-3 px-4">{citation.location}</td>
                      <td className="py-3 px-4">{formatCurrency(citation.fineAmount)}</td>
                      <td className="py-3 px-4 font-semibold">
                        {formatCurrency(citation.totalDue)}
                      </td>
                      <td className="py-3 px-4">
                        <span
                          className={`px-2 py-1 rounded text-xs font-semibold ${
                            citation.status === 'PAID'
                              ? 'bg-green-100 text-green-800'
                              : citation.status === 'VOIDED'
                              ? 'bg-gray-100 text-gray-800'
                              : citation.isOverdue
                              ? 'bg-red-100 text-red-800'
                              : 'bg-yellow-100 text-yellow-800'
                          }`}
                        >
                          {citation.status}
                          {citation.isOverdue && citation.status === 'UNPAID' ? ' (OVERDUE)' : ''}
                        </span>
                      </td>
                    </tr>
                  ))
                )}
              </tbody>
            </table>
          </div>
        )}
      </div>
    </div>
  );
}
