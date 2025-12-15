import { useState, useEffect } from 'react';
import { Plus, MessageSquare, CheckCircle, XCircle, Clock, ThumbsUp, ThumbsDown } from 'lucide-react';
import { citationsAPI, appealsAPI } from '../services/api';
import type { Citation, Appeal } from '../types';

interface AppealsProps {
  isAdmin: boolean;
}

export function Appeals({ isAdmin }: AppealsProps) {
  const [appeals, setAppeals] = useState<Appeal[]>([]);
  const [citations, setCitations] = useState<Citation[]>([]);
  const [loading, setLoading] = useState(true);
  const [showNewAppeal, setShowNewAppeal] = useState(false);
  const [citationNumber, setCitationNumber] = useState('');
  const [reason, setReason] = useState('');
  const [description, setDescription] = useState('');
  const [submitting, setSubmitting] = useState(false);
  const [processing, setProcessing] = useState<string | null>(null);

  useEffect(() => {
    loadData();
  }, [isAdmin]);

  const loadData = async () => {
    setLoading(true);
    try {
      // Both admins and users see pending appeals (admins can approve/deny them)
      const appealsData = await appealsAPI.getPending();
      const citationsData = await citationsAPI.getAll();
      setAppeals(appealsData);
      setCitations(citationsData);
    } catch (error) {
      console.error('Failed to load data:', error);
    } finally {
      setLoading(false);
    }
  };

  const handleSubmitAppeal = async (e: React.FormEvent) => {
    e.preventDefault();
    setSubmitting(true);

    try {
      // Combine reason and description for the backend
      const fullReason = `${reason}\n\n${description}`;

      const response = await fetch('/api/appeals', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          citationNumber: citationNumber.toUpperCase(),
          reason: fullReason,
        }),
      });

      if (!response.ok) {
        throw new Error('Failed to submit appeal');
      }

      setShowNewAppeal(false);
      setCitationNumber('');
      setReason('');
      setDescription('');
      loadData();
      alert('Appeal submitted successfully!');
    } catch (error) {
      console.error('Failed to submit appeal:', error);
      alert('Failed to submit appeal. Please check the citation number and try again.');
    } finally {
      setSubmitting(false);
    }
  };

  const handleApprove = async (appealId: number) => {
    setProcessing(appealId.toString());
    try {
      const response = await fetch(`/api/appeals/${appealId}/approve`, {
        method: 'PUT',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          reviewer: 'ADMIN001',
          notes: 'Approved by administrator',
        }),
      });

      if (!response.ok) {
        throw new Error('Failed to approve appeal');
      }

      loadData();
      alert('Appeal approved successfully!');
    } catch (error) {
      console.error('Failed to approve appeal:', error);
      alert('Failed to approve appeal. Please try again.');
    } finally {
      setProcessing(null);
    }
  };

  const handleDeny = async (appealId: number) => {
    setProcessing(appealId.toString());
    try {
      const response = await fetch(`/api/appeals/${appealId}/deny`, {
        method: 'PUT',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          reviewer: 'ADMIN001',
          notes: 'Denied by administrator',
        }),
      });

      if (!response.ok) {
        throw new Error('Failed to deny appeal');
      }

      loadData();
      alert('Appeal denied.');
    } catch (error) {
      console.error('Failed to deny appeal:', error);
      alert('Failed to deny appeal. Please try again.');
    } finally {
      setProcessing(null);
    }
  };

  const getCitationByCitationId = (citationId: number) => {
    return citations.find(c => c.citationId === citationId);
  };

  const reasonOptions = [
    'Meter malfunction',
    'Emergency situation',
    'Incorrect signage',
    'Vehicle was stolen',
    'Medical emergency',
    'Other',
  ];

  if (loading) {
    return (
      <div className="max-w-4xl mx-auto text-center py-12">
        <div className="inline-block animate-spin rounded-full h-8 w-8 border-b-2 border-blue-600"></div>
        <p className="mt-4 text-gray-600">Loading appeals...</p>
      </div>
    );
  }

  return (
    <div className="max-w-4xl mx-auto">
      <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-6 mb-6">
        <div className="flex items-center justify-between mb-6">
          <div>
            <h2 className="text-gray-900">
              {isAdmin ? 'Appeals Management (Administrator)' : 'My Appeals'}
            </h2>
            <p className="text-gray-600 mt-1">
              {isAdmin
                ? 'Review and process citation appeals'
                : 'Submit an appeal if you believe a citation was issued in error'}
            </p>
          </div>
          {!isAdmin && (
            <button
              onClick={() => setShowNewAppeal(!showNewAppeal)}
              className="px-4 py-2 bg-blue-600 text-white rounded-lg hover:bg-blue-700 flex items-center gap-2"
            >
              <Plus className="w-5 h-5" />
              New Appeal
            </button>
          )}
        </div>

        {!isAdmin && showNewAppeal && (
          <form onSubmit={handleSubmitAppeal} className="bg-gray-50 rounded-lg p-6 mb-6">
            <h3 className="text-gray-900 mb-4">Submit New Appeal</h3>

            <div className="space-y-4">
              <div>
                <label className="block text-gray-700 mb-2">
                  Citation Number
                </label>
                <input
                  type="text"
                  value={citationNumber}
                  onChange={(e) => setCitationNumber(e.target.value.toUpperCase())}
                  required
                  placeholder="Enter citation number (e.g., PCM-2025-001)"
                  className="w-full px-4 py-2 border border-gray-300 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
                />
                <p className="text-gray-600 text-sm mt-1">
                  Enter the citation number found on your parking ticket
                </p>
              </div>

              <div>
                <label className="block text-gray-700 mb-2">
                  Reason for Appeal
                </label>
                <select
                  value={reason}
                  onChange={(e) => setReason(e.target.value)}
                  required
                  className="w-full px-4 py-2 border border-gray-300 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
                >
                  <option value="">Select a reason...</option>
                  {reasonOptions.map((opt) => (
                    <option key={opt} value={opt}>
                      {opt}
                    </option>
                  ))}
                </select>
              </div>

              <div>
                <label className="block text-gray-700 mb-2">
                  Detailed Explanation
                </label>
                <textarea
                  value={description}
                  onChange={(e) => setDescription(e.target.value)}
                  required
                  rows={4}
                  className="w-full px-4 py-2 border border-gray-300 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
                  placeholder="Please provide a detailed explanation for your appeal..."
                />
              </div>

              <div className="flex gap-3">
                <button
                  type="submit"
                  disabled={submitting}
                  className="px-6 py-2 bg-blue-600 text-white rounded-lg hover:bg-blue-700 disabled:opacity-50"
                >
                  {submitting ? 'Submitting...' : 'Submit Appeal'}
                </button>
                <button
                  type="button"
                  onClick={() => setShowNewAppeal(false)}
                  className="px-6 py-2 bg-gray-200 text-gray-700 rounded-lg hover:bg-gray-300"
                >
                  Cancel
                </button>
              </div>
            </div>
          </form>
        )}
      </div>

      <div className="space-y-4">
        {appeals.length > 0 ? (
          appeals.map((appeal) => {
            const citation = getCitationByCitationId(appeal.citationId);
            return (
              <div
                key={appeal.appealId}
                className="bg-white border border-gray-200 rounded-lg p-6"
              >
                <div className="flex items-start justify-between mb-4">
                  <div>
                    <div className="text-gray-900 mb-1">
                      Appeal #{appeal.appealId}
                    </div>
                    {citation && (
                      <div className="text-gray-600">
                        Citation: {citation.citationNumber} - License Plate: {citation.licensePlate || 'N/A'}
                      </div>
                    )}
                  </div>
                  <div
                    className={`px-3 py-1 rounded-full border flex items-center gap-2 ${
                      appeal.status === 'PENDING'
                        ? 'bg-yellow-100 text-yellow-800 border-yellow-200'
                        : appeal.status === 'APPROVED'
                        ? 'bg-green-100 text-green-800 border-green-200'
                        : 'bg-red-100 text-red-800 border-red-200'
                    }`}
                  >
                    {appeal.status === 'PENDING' && <Clock className="w-4 h-4" />}
                    {appeal.status === 'APPROVED' && <CheckCircle className="w-4 h-4" />}
                    {appeal.status === 'DENIED' && <XCircle className="w-4 h-4" />}
                    <span className="capitalize">{appeal.status.toLowerCase()}</span>
                  </div>
                </div>

                <div className="bg-gray-50 rounded-lg p-4 mb-4">
                  <div className="flex items-start gap-3">
                    <MessageSquare className="w-5 h-5 text-gray-400 flex-shrink-0 mt-0.5" />
                    <div>
                      <div className="text-gray-600 whitespace-pre-wrap">{appeal.reason}</div>
                    </div>
                  </div>
                </div>

                <div className="flex items-center justify-between text-gray-600">
                  <div>
                    Submitted: {new Date(appeal.appealDate).toLocaleDateString()}
                  </div>
                  {appeal.reviewDate && (
                    <div>
                      Reviewed: {new Date(appeal.reviewDate).toLocaleDateString()}
                    </div>
                  )}
                </div>

                {isAdmin && appeal.status === 'PENDING' && (
                  <div className="flex gap-3 mt-4 pt-4 border-t border-gray-200">
                    <button
                      onClick={() => handleApprove(appeal.appealId)}
                      disabled={processing === appeal.appealId.toString()}
                      className="flex-1 flex items-center justify-center gap-2 px-4 py-2 bg-green-600 text-white rounded-lg hover:bg-green-700 disabled:opacity-50"
                    >
                      <ThumbsUp className="w-4 h-4" />
                      {processing === appeal.appealId.toString() ? 'Processing...' : 'Approve'}
                    </button>
                    <button
                      onClick={() => handleDeny(appeal.appealId)}
                      disabled={processing === appeal.appealId.toString()}
                      className="flex-1 flex items-center justify-center gap-2 px-4 py-2 bg-red-600 text-white rounded-lg hover:bg-red-700 disabled:opacity-50"
                    >
                      <ThumbsDown className="w-4 h-4" />
                      {processing === appeal.appealId.toString() ? 'Processing...' : 'Deny'}
                    </button>
                  </div>
                )}
              </div>
            );
          })
        ) : (
          <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-12 text-center">
            <MessageSquare className="w-12 h-12 text-gray-400 mx-auto mb-4" />
            <p className="text-gray-900">No appeals {isAdmin ? 'found' : 'submitted'}</p>
            <p className="text-gray-600 mt-2">
              {isAdmin
                ? 'There are no appeals to review at this time'
                : 'Click "New Appeal" to submit an appeal for a citation'}
            </p>
          </div>
        )}
      </div>
    </div>
  );
}
