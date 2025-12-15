import { useState, useEffect } from 'react';
import { Filter, Mail, CheckCircle, Calendar, MapPin } from 'lucide-react';
import { citationsAPI } from '../services/api';
import type { Citation } from '../types';

export function AllCitations() {
  const [citations, setCitations] = useState<Citation[]>([]);
  const [filteredCitations, setFilteredCitations] = useState<Citation[]>([]);
  const [loading, setLoading] = useState(true);
  const [filterStatus, setFilterStatus] = useState<string>('all');
  const [sendingReminder, setSendingReminder] = useState<string | null>(null);

  useEffect(() => {
    loadCitations();
  }, []);

  useEffect(() => {
    if (filterStatus === 'all') {
      setFilteredCitations(citations);
    } else if (filterStatus === 'overdue') {
      setFilteredCitations(citations.filter(c => c.isOverdue && c.status !== 'PAID'));
    } else if (filterStatus === 'pending') {
      setFilteredCitations(citations.filter(c => !c.isOverdue && c.status !== 'PAID' && c.status !== 'UNDER_APPEAL'));
    } else if (filterStatus === 'paid') {
      setFilteredCitations(citations.filter(c => c.status === 'PAID'));
    } else if (filterStatus === 'appealed') {
      setFilteredCitations(citations.filter(c => c.status === 'UNDER_APPEAL'));
    }
  }, [citations, filterStatus]);

  const loadCitations = async () => {
    setLoading(true);
    try {
      const data = await citationsAPI.getAll();
      setCitations(data);
    } catch (error) {
      console.error('Failed to load citations:', error);
    } finally {
      setLoading(false);
    }
  };

  const handleSendReminder = async (citationId: string) => {
    setSendingReminder(citationId);
    try {
      // Call the backend API to send reminder
      await fetch(`/api/citations/${citationId}/send-reminder`, {
        method: 'POST',
      });
      alert('Payment reminder sent successfully!');
    } catch (error) {
      console.error('Failed to send reminder:', error);
      alert('Failed to send reminder. Please try again.');
    } finally {
      setSendingReminder(null);
    }
  };

  const getStatusCount = (status: string) => {
    if (status === 'overdue') {
      return citations.filter(c => c.isOverdue && c.status !== 'PAID').length;
    } else if (status === 'pending') {
      return citations.filter(c => !c.isOverdue && c.status !== 'PAID' && c.status !== 'UNDER_APPEAL').length;
    } else if (status === 'paid') {
      return citations.filter(c => c.status === 'PAID').length;
    } else if (status === 'appealed') {
      return citations.filter(c => c.status === 'UNDER_APPEAL').length;
    }
    return 0;
  };

  if (loading) {
    return (
      <div className="max-w-6xl mx-auto text-center py-12">
        <div className="inline-block animate-spin rounded-full h-8 w-8 border-b-2 border-blue-600"></div>
        <p className="mt-4 text-gray-600">Loading citations...</p>
      </div>
    );
  }

  return (
    <div className="max-w-6xl mx-auto">
      <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-6 mb-6">
        <div className="flex items-center justify-between mb-6">
          <h2 className="text-gray-900">All Citations (Administrator View)</h2>
          <div className="flex items-center gap-2 text-gray-600">
            <Filter className="w-5 h-5" />
            <span>Filter by status:</span>
          </div>
        </div>

        <div className="grid grid-cols-2 sm:grid-cols-5 gap-3">
          <button
            onClick={() => setFilterStatus('all')}
            className={`py-3 px-4 rounded-lg border-2 transition-all ${
              filterStatus === 'all'
                ? 'border-blue-600 bg-blue-50 text-blue-700'
                : 'border-gray-200 text-gray-700 hover:border-gray-300'
            }`}
          >
            <div className="text-gray-900">{citations.length}</div>
            <div className="text-sm">All</div>
          </button>

          <button
            onClick={() => setFilterStatus('pending')}
            className={`py-3 px-4 rounded-lg border-2 transition-all ${
              filterStatus === 'pending'
                ? 'border-yellow-600 bg-yellow-50 text-yellow-700'
                : 'border-gray-200 text-gray-700 hover:border-gray-300'
            }`}
          >
            <div className="text-gray-900">{getStatusCount('pending')}</div>
            <div className="text-sm">Pending</div>
          </button>

          <button
            onClick={() => setFilterStatus('overdue')}
            className={`py-3 px-4 rounded-lg border-2 transition-all ${
              filterStatus === 'overdue'
                ? 'border-red-600 bg-red-50 text-red-700'
                : 'border-gray-200 text-gray-700 hover:border-gray-300'
            }`}
          >
            <div className="text-gray-900">{getStatusCount('overdue')}</div>
            <div className="text-sm">Overdue</div>
          </button>

          <button
            onClick={() => setFilterStatus('paid')}
            className={`py-3 px-4 rounded-lg border-2 transition-all ${
              filterStatus === 'paid'
                ? 'border-green-600 bg-green-50 text-green-700'
                : 'border-gray-200 text-gray-700 hover:border-gray-300'
            }`}
          >
            <div className="text-gray-900">{getStatusCount('paid')}</div>
            <div className="text-sm">Paid</div>
          </button>

          <button
            onClick={() => setFilterStatus('appealed')}
            className={`py-3 px-4 rounded-lg border-2 transition-all ${
              filterStatus === 'appealed'
                ? 'border-purple-600 bg-purple-50 text-purple-700'
                : 'border-gray-200 text-gray-700 hover:border-gray-300'
            }`}
          >
            <div className="text-gray-900">{getStatusCount('appealed')}</div>
            <div className="text-sm">Appealed</div>
          </button>
        </div>
      </div>

      <div className="space-y-4">
        {filteredCitations.length > 0 ? (
          filteredCitations.map((citation) => (
            <div
              key={citation.citationId}
              className="bg-white border border-gray-200 rounded-lg p-6 hover:shadow-md transition-shadow"
            >
              <div className="flex items-start justify-between mb-4">
                <div>
                  <div className="text-gray-900 mb-1">
                    Citation #{citation.citationNumber}
                  </div>
                  <div className="text-gray-600">Vehicle ID: {citation.vehicleId}</div>
                </div>
                <div
                  className={`px-3 py-1 rounded-full border flex items-center gap-2 ${
                    citation.status === 'PAID'
                      ? 'bg-green-100 text-green-800 border-green-200'
                      : citation.isOverdue
                      ? 'bg-red-100 text-red-800 border-red-200'
                      : citation.status === 'UNDER_APPEAL'
                      ? 'bg-purple-100 text-purple-800 border-purple-200'
                      : 'bg-yellow-100 text-yellow-800 border-yellow-200'
                  }`}
                >
                  {citation.status === 'PAID' && <CheckCircle className="w-4 h-4" />}
                  <span className="capitalize">{citation.status.toLowerCase().replace('_', ' ')}</span>
                </div>
              </div>

              <div className="grid grid-cols-2 gap-4 mb-4">
                <div>
                  <div className="text-gray-600 mb-1">Violation Type</div>
                  <div className="text-gray-900">{citation.violationType.replace('_', ' ')}</div>
                </div>
                <div>
                  <div className="text-gray-600 mb-1">Amount Due</div>
                  <div className="text-gray-900">
                    ${citation.totalDue.toFixed(2)}
                    {citation.totalDue > citation.fineAmount && (
                      <span className="text-red-600 ml-2 text-sm">
                        (Fine: ${citation.fineAmount})
                      </span>
                    )}
                  </div>
                </div>
              </div>

              <div className="flex items-center gap-4 mb-4 text-gray-600">
                <div className="flex items-center gap-2">
                  <Calendar className="w-4 h-4" />
                  {new Date(citation.violationDate).toLocaleDateString()}
                </div>
                <div className="flex items-center gap-2">
                  <MapPin className="w-4 h-4" />
                  {citation.location}
                </div>
              </div>

              <div className="flex items-center justify-between pt-4 border-t border-gray-200">
                <div className="text-gray-600">
                  Officer: {citation.officerBadge}
                </div>

                {citation.status !== 'PAID' && (
                  <button
                    onClick={() => handleSendReminder(citation.citationId.toString())}
                    disabled={sendingReminder === citation.citationId.toString()}
                    className="flex items-center gap-2 px-4 py-2 bg-blue-600 text-white rounded-lg hover:bg-blue-700 disabled:opacity-50 disabled:cursor-not-allowed"
                  >
                    <Mail className="w-4 h-4" />
                    {sendingReminder === citation.citationId.toString() ? 'Sending...' : 'Send Reminder'}
                  </button>
                )}

                {citation.status === 'PAID' && (
                  <div className="flex items-center gap-2 text-green-600 font-medium">
                    <CheckCircle className="w-5 h-5" />
                    Payment Received
                  </div>
                )}
              </div>
            </div>
          ))
        ) : (
          <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-12 text-center">
            <p className="text-gray-600">
              No {filterStatus !== 'all' ? filterStatus : ''} citations found
            </p>
          </div>
        )}
      </div>
    </div>
  );
}
