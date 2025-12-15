import { useState } from 'react';
import { Search, AlertCircle, Calendar, MapPin, CheckCircle, CreditCard, X } from 'lucide-react';
import { citationsAPI } from '../services/api';
import type { Citation } from '../types';

interface SearchCitationsProps {
  isAdmin: boolean;
}

export function SearchCitations({ isAdmin }: SearchCitationsProps) {
  const [searchType, setSearchType] = useState<'plate' | 'number'>('plate');
  const [searchValue, setSearchValue] = useState('');
  const [results, setResults] = useState<Citation[]>([]);
  const [loading, setLoading] = useState(false);
  const [showPaymentModal, setShowPaymentModal] = useState(false);
  const [selectedCitation, setSelectedCitation] = useState<Citation | null>(null);
  const [paymentMethod, setPaymentMethod] = useState<'CASH' | 'CARD' | 'CHECK' | 'ONLINE'>('CARD');
  const [processing, setProcessing] = useState(false);
  const [paymentSuccess, setPaymentSuccess] = useState(false);
  const [transactionId, setTransactionId] = useState('');

  const handleSearch = async () => {
    if (!searchValue.trim()) return;

    setLoading(true);
    try {
      if (searchType === 'plate') {
        const citations = await citationsAPI.searchByPlate(searchValue);
        setResults(citations);
      } else {
        const citation = await citationsAPI.searchByNumber(searchValue);
        setResults(citation ? [citation] : []);
      }
    } catch (error) {
      console.error('Search failed:', error);
    } finally {
      setLoading(false);
    }
  };

  const handlePayNow = (citation: Citation) => {
    setSelectedCitation(citation);
    setShowPaymentModal(true);
    setPaymentSuccess(false);
    setTransactionId('');
  };

  const handlePayment = async () => {
    if (!selectedCitation) return;

    setProcessing(true);
    try {
      const response = await fetch('/api/payments', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({
          citationNumber: selectedCitation.citationNumber,
          amount: selectedCitation.totalDue,
          method: paymentMethod,
        }),
      });

      const json = await response.json();

      if (!response.ok) {
        throw new Error(json.error || 'Payment processing failed');
      }

      setPaymentSuccess(true);
      setTransactionId(json.data.transactionId);

      // Refresh search results to show updated payment status
      setTimeout(() => {
        handleSearch();
        setShowPaymentModal(false);
        setSelectedCitation(null);
      }, 3000);
    } catch (error) {
      console.error('Payment failed:', error);
      alert('Payment processing failed. Please try again.');
    } finally {
      setProcessing(false);
    }
  };


  return (
    <div className="max-w-4xl mx-auto">
      <div className="bg-white rounded-lg shadow-sm border border-gray-200 p-6">
        <h2 className="text-gray-900 mb-6">Search for Citations</h2>
        
        <div className="space-y-4">
          <div className="flex gap-4">
            <button
              onClick={() => setSearchType('plate')}
              className={`flex-1 py-3 px-4 rounded-lg border-2 transition-all ${
                searchType === 'plate'
                  ? 'border-blue-600 bg-blue-50 text-blue-700'
                  : 'border-gray-200 text-gray-700 hover:border-gray-300'
              }`}
            >
              License Plate
            </button>
            <button
              onClick={() => setSearchType('number')}
              className={`flex-1 py-3 px-4 rounded-lg border-2 transition-all ${
                searchType === 'number'
                  ? 'border-blue-600 bg-blue-50 text-blue-700'
                  : 'border-gray-200 text-gray-700 hover:border-gray-300'
              }`}
            >
              Citation Number
            </button>
          </div>

          <div className="flex gap-3">
            <div className="flex-1">
              <input
                type="text"
                value={searchValue}
                onChange={(e) => setSearchValue(e.target.value.toUpperCase())}
                onKeyDown={(e) => e.key === 'Enter' && handleSearch()}
                placeholder={
                  searchType === 'plate'
                    ? 'Enter license plate (e.g., ABC1234)'
                    : 'Enter citation number (e.g., NYC-2024-001234)'
                }
                className="w-full px-4 py-3 border border-gray-300 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500 focus:border-transparent"
              />
            </div>
            <button
              onClick={handleSearch}
              disabled={loading}
              className="px-6 py-3 bg-blue-600 text-white rounded-lg hover:bg-blue-700 disabled:opacity-50 disabled:cursor-not-allowed flex items-center gap-2"
            >
              <Search className="w-5 h-5" />
              Search
            </button>
          </div>
        </div>

        {loading && (
          <div className="mt-8 text-center py-12">
            <div className="inline-block animate-spin rounded-full h-8 w-8 border-b-2 border-blue-600"></div>
            <p className="mt-4 text-gray-600">Searching...</p>
          </div>
        )}

        {!loading && results.length > 0 && (
          <div className="mt-8 space-y-4">
            <div className="flex items-center justify-between">
              <h3 className="text-gray-900">
                {results.length} {results.length === 1 ? 'Citation' : 'Citations'} Found
              </h3>
            </div>
            
            {results.map((citation) => (
              <div
                key={citation.citationId}
                className="bg-white border border-gray-200 rounded-lg p-6 hover:shadow-md transition-shadow"
              >
                <div className="flex items-start justify-between mb-4">
                  <div>
                    <div className="text-gray-900 mb-1">
                      Citation #{citation.citationNumber}
                    </div>
                    <div className="text-gray-600">
                      {citation.licensePlate ? (
                        <>
                          License Plate: {citation.licensePlate}
                          {citation.vehicleMake && citation.vehicleModel && (
                            <span className="ml-2">
                              ({citation.vehicleMake} {citation.vehicleModel})
                            </span>
                          )}
                        </>
                      ) : (
                        <>Vehicle ID: {citation.vehicleId}</>
                      )}
                    </div>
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
                  {citation.status === 'PAID' ? (
                    <div className="flex items-center gap-2 text-green-600 font-medium">
                      <CheckCircle className="w-5 h-5" />
                      Paid
                    </div>
                  ) : (
                    <button
                      onClick={() => handlePayNow(citation)}
                      className="flex items-center gap-2 px-4 py-2 bg-blue-600 text-white rounded-lg hover:bg-blue-700 transition-colors"
                    >
                      <CreditCard className="w-4 h-4" />
                      Pay Now ${citation.totalDue.toFixed(2)}
                    </button>
                  )}
                </div>
              </div>
            ))}
          </div>
        )}

        {!loading && searchValue && results.length === 0 && (
          <div className="mt-8 text-center py-12 bg-gray-50 rounded-lg">
            <AlertCircle className="w-12 h-12 text-gray-400 mx-auto mb-4" />
            <p className="text-gray-900">No citations found</p>
            <p className="text-gray-600 mt-2">
              Try searching with a different {searchType === 'plate' ? 'license plate' : 'citation number'}
            </p>
          </div>
        )}
      </div>

      {/* Payment Modal */}
      {showPaymentModal && selectedCitation && (
        <div className="fixed inset-0 bg-black bg-opacity-50 flex items-center justify-center z-50 p-4">
          <div className="bg-white rounded-lg shadow-xl max-w-md w-full">
            <div className="p-6">
              <div className="flex items-center justify-between mb-6">
                <h3 className="text-xl font-semibold text-gray-900">
                  {paymentSuccess ? 'Payment Successful!' : 'Pay Citation'}
                </h3>
                {!processing && (
                  <button
                    onClick={() => setShowPaymentModal(false)}
                    className="text-gray-400 hover:text-gray-600"
                  >
                    <X className="w-6 h-6" />
                  </button>
                )}
              </div>

              {!paymentSuccess ? (
                <>
                  <div className="mb-6 p-4 bg-gray-50 rounded-lg">
                    <div className="text-sm text-gray-600 mb-1">Citation Number</div>
                    <div className="font-semibold text-gray-900">{selectedCitation.citationNumber}</div>

                    <div className="text-sm text-gray-600 mt-3 mb-1">Violation Type</div>
                    <div className="text-gray-900">{selectedCitation.violationType.replace('_', ' ')}</div>

                    <div className="text-sm text-gray-600 mt-3 mb-1">Amount Due</div>
                    <div className="text-2xl font-bold text-gray-900">${selectedCitation.totalDue.toFixed(2)}</div>
                    {selectedCitation.totalDue > selectedCitation.fineAmount && (
                      <div className="text-sm text-red-600 mt-1">
                        Includes late fee (Original fine: ${selectedCitation.fineAmount.toFixed(2)})
                      </div>
                    )}
                  </div>

                  <div className="mb-6">
                    <label className="block text-sm font-medium text-gray-700 mb-3">
                      Payment Method
                    </label>
                    <div className="grid grid-cols-2 gap-3">
                      {(['CARD', 'CASH', 'CHECK', 'ONLINE'] as const).map((method) => (
                        <button
                          key={method}
                          onClick={() => setPaymentMethod(method)}
                          className={`py-3 px-4 rounded-lg border-2 transition-all ${
                            paymentMethod === method
                              ? 'border-blue-600 bg-blue-50 text-blue-700'
                              : 'border-gray-200 text-gray-700 hover:border-gray-300'
                          }`}
                        >
                          {method === 'CARD' && 'Credit/Debit Card'}
                          {method === 'CASH' && 'Cash'}
                          {method === 'CHECK' && 'Check'}
                          {method === 'ONLINE' && 'Online Payment'}
                        </button>
                      ))}
                    </div>
                  </div>

                  <div className="flex gap-3">
                    <button
                      onClick={handlePayment}
                      disabled={processing}
                      className="flex-1 px-6 py-3 bg-blue-600 text-white rounded-lg hover:bg-blue-700 disabled:opacity-50 disabled:cursor-not-allowed font-medium"
                    >
                      {processing ? 'Processing...' : `Pay $${selectedCitation.totalDue.toFixed(2)}`}
                    </button>
                    <button
                      onClick={() => setShowPaymentModal(false)}
                      disabled={processing}
                      className="px-6 py-3 bg-gray-200 text-gray-700 rounded-lg hover:bg-gray-300 disabled:opacity-50"
                    >
                      Cancel
                    </button>
                  </div>
                </>
              ) : (
                <div className="text-center py-6">
                  <div className="w-16 h-16 bg-green-100 rounded-full flex items-center justify-center mx-auto mb-4">
                    <CheckCircle className="w-10 h-10 text-green-600" />
                  </div>
                  <p className="text-lg font-semibold text-gray-900 mb-2">Payment Received</p>
                  <p className="text-gray-600 mb-4">
                    Your payment of ${selectedCitation.totalDue.toFixed(2)} has been processed successfully.
                  </p>
                  {transactionId && (
                    <div className="bg-gray-50 rounded-lg p-3 mb-4">
                      <div className="text-sm text-gray-600 mb-1">Transaction ID</div>
                      <div className="font-mono text-sm text-gray-900">{transactionId}</div>
                    </div>
                  )}
                  <p className="text-sm text-gray-500">
                    This window will close automatically...
                  </p>
                </div>
              )}
            </div>
          </div>
        </div>
      )}
    </div>
  );
}
