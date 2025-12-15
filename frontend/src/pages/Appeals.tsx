import { useState, useEffect } from 'react';
import { Shield, AlertCircle, RefreshCw, CheckCircle, XCircle } from 'lucide-react';
import { api } from '../services/api';
import type { Appeal } from '../types';

interface AppealsProps {
  admin: { fullName: string } | null;
}

export function Appeals({ admin }: AppealsProps) {
  const [appeals, setAppeals] = useState<Appeal[]>([]);
  const [loading, setLoading] = useState(true);
  const [error, setError] = useState('');
  const [selectedAppeal, setSelectedAppeal] = useState<Appeal | null>(null);
  const [reviewNotes, setReviewNotes] = useState('');
  const [processing, setProcessing] = useState(false);

  const loadAppeals = async () => {
    setLoading(true);
    setError('');

    try {
      const response = await api.getPendingAppeals();
      if (response.success && response.data) {
        setAppeals(response.data);
      } else {
        setError(response.error || 'Failed to load appeals');
      }
    } catch (err) {
      setError('An error occurred while loading appeals');
    } finally {
      setLoading(false);
    }
  };

  useEffect(() => {
    loadAppeals();
  }, []);

  const handleApprove = async () => {
    if (!selectedAppeal || !admin) return;

    setProcessing(true);
    try {
      const response = await api.approveAppeal(
        selectedAppeal.appealId,
        admin.fullName,
        reviewNotes
      );

      if (response.success) {
        setSelectedAppeal(null);
        setReviewNotes('');
        await loadAppeals();
      } else {
        setError(response.error || 'Failed to approve appeal');
      }
    } catch (err) {
      setError('An error occurred while approving appeal');
    } finally {
      setProcessing(false);
    }
  };

  const handleDeny = async () => {
    if (!selectedAppeal || !admin) return;

    setProcessing(true);
    try {
      const response = await api.denyAppeal(
        selectedAppeal.appealId,
        admin.fullName,
        reviewNotes
      );

      if (response.success) {
        setSelectedAppeal(null);
        setReviewNotes('');
        await loadAppeals();
      } else {
        setError(response.error || 'Failed to deny appeal');
      }
    } catch (err) {
      setError('An error occurred while denying appeal');
    } finally {
      setProcessing(false);
    }
  };

  const formatDate = (dateString: string) => {
    if (!dateString || dateString === 'null') return 'N/A';
    return new Date(dateString).toLocaleDateString();
  };

  return (
    <div className="max-w-7xl mx-auto p-6">
      <div className="bg-white rounded-lg shadow-lg p-8">
        <div className="flex items-center justify-between mb-6">
          <h1 className="text-3xl font-bold text-gray-800 flex items-center gap-3">
            <Shield className="w-8 h-8" />
            Pending Appeals
          </h1>
          <button
            onClick={loadAppeals}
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
            <p className="text-gray-600">Loading appeals...</p>
          </div>
        ) : appeals.length === 0 ? (
          <div className="text-center py-12 text-gray-500">
            <Shield className="w-12 h-12 mx-auto mb-4 text-gray-300" />
            <p>No pending appeals</p>
          </div>
        ) : (
          <div className="space-y-4">
            {appeals.map((appeal) => (
              <div
                key={appeal.appealId}
                className="border border-gray-200 rounded-lg p-6 hover:shadow-md transition-shadow"
              >
                <div className="flex justify-between items-start mb-4">
                  <div>
                    <div className="text-sm text-gray-500">Appeal ID: {appeal.appealId}</div>
                    <div className="text-sm text-gray-500">
                      Citation ID: {appeal.citationId}
                    </div>
                    <div className="text-sm text-gray-500">
                      Submitted: {formatDate(appeal.appealDate)}
                    </div>
                  </div>
                  <span className="px-3 py-1 bg-yellow-100 text-yellow-800 rounded-full text-sm font-semibold">
                    {appeal.status}
                  </span>
                </div>

                <div className="mb-4">
                  <div className="font-semibold text-gray-700 mb-2">Appeal Reason:</div>
                  <p className="text-gray-600 bg-gray-50 p-4 rounded-lg">{appeal.reason}</p>
                </div>

                {selectedAppeal?.appealId === appeal.appealId ? (
                  <div className="border-t pt-4 mt-4">
                    <div className="mb-4">
                      <label className="block font-semibold text-gray-700 mb-2">
                        Review Notes:
                      </label>
                      <textarea
                        value={reviewNotes}
                        onChange={(e) => setReviewNotes(e.target.value)}
                        className="w-full px-4 py-3 border border-gray-300 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
                        rows={4}
                        placeholder="Enter review notes..."
                        required
                      />
                    </div>
                    <div className="flex gap-3">
                      <button
                        onClick={handleApprove}
                        disabled={processing || !reviewNotes.trim()}
                        className="flex-1 px-4 py-2 bg-green-600 text-white rounded-lg font-semibold hover:bg-green-700 disabled:opacity-50 flex items-center justify-center gap-2"
                      >
                        <CheckCircle className="w-5 h-5" />
                        {processing ? 'Processing...' : 'Approve Appeal'}
                      </button>
                      <button
                        onClick={handleDeny}
                        disabled={processing || !reviewNotes.trim()}
                        className="flex-1 px-4 py-2 bg-red-600 text-white rounded-lg font-semibold hover:bg-red-700 disabled:opacity-50 flex items-center justify-center gap-2"
                      >
                        <XCircle className="w-5 h-5" />
                        {processing ? 'Processing...' : 'Deny Appeal'}
                      </button>
                      <button
                        onClick={() => {
                          setSelectedAppeal(null);
                          setReviewNotes('');
                        }}
                        disabled={processing}
                        className="px-4 py-2 bg-gray-300 text-gray-700 rounded-lg font-semibold hover:bg-gray-400 disabled:opacity-50"
                      >
                        Cancel
                      </button>
                    </div>
                  </div>
                ) : (
                  <button
                    onClick={() => setSelectedAppeal(appeal)}
                    className="px-4 py-2 bg-blue-600 text-white rounded-lg font-semibold hover:bg-blue-700"
                  >
                    Review Appeal
                  </button>
                )}
              </div>
            ))}
          </div>
        )}
      </div>
    </div>
  );
}
