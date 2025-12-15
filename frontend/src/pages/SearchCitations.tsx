import { useState } from 'react';
import { Search, AlertCircle, DollarSign, Calendar, MapPin, FileText } from 'lucide-react';
import { api } from '../services/api';
import type { CitationDetail } from '../types';

export function SearchCitations() {
  const [searchType, setSearchType] = useState<'plate' | 'citation'>('plate');
  const [searchValue, setSearchValue] = useState('');
  const [loading, setLoading] = useState(false);
  const [results, setResults] = useState<CitationDetail[]>([]);
  const [error, setError] = useState('');

  const handleSearch = async (e: React.FormEvent) => {
    e.preventDefault();
    setError('');
    setLoading(true);
    setResults([]);

    try {
      let response;
      if (searchType === 'plate') {
        response = await api.getCitationsByPlate(searchValue.toUpperCase());
      } else {
        const singleResult = await api.getCitationByNumber(searchValue.toUpperCase());
        response = {
          success: singleResult.success,
          data: singleResult.data ? [singleResult.data] : [],
          error: singleResult.error,
        };
      }

      if (response.success && response.data) {
        setResults(response.data);
        if (response.data.length === 0) {
          setError('No citations found');
        }
      } else {
        setError(response.error || 'Search failed');
      }
    } catch (err) {
      setError('An error occurred while searching');
    } finally {
      setLoading(false);
    }
  };

  const formatDate = (dateString: string) => {
    if (!dateString || dateString === 'null') return 'N/A';
    return new Date(dateString).toLocaleDateString();
  };

  const formatCurrency = (amount: number) => {
    return `$${amount.toFixed(2)}`;
  };

  return (
    <div className="max-w-6xl mx-auto p-6">
      <div className="bg-white rounded-lg shadow-lg p-8">
        <h1 className="text-3xl font-bold text-gray-800 mb-6">Search Citations</h1>

        <form onSubmit={handleSearch} className="mb-8">
          <div className="flex gap-4 mb-4">
            <label className="flex items-center">
              <input
                type="radio"
                value="plate"
                checked={searchType === 'plate'}
                onChange={(e) => setSearchType(e.target.value as 'plate')}
                className="mr-2"
              />
              <span className="text-gray-700">Search by License Plate</span>
            </label>
            <label className="flex items-center">
              <input
                type="radio"
                value="citation"
                checked={searchType === 'citation'}
                onChange={(e) => setSearchType(e.target.value as 'citation')}
                className="mr-2"
              />
              <span className="text-gray-700">Search by Citation Number</span>
            </label>
          </div>

          <div className="flex gap-4">
            <div className="flex-1">
              <input
                type="text"
                value={searchValue}
                onChange={(e) => setSearchValue(e.target.value)}
                placeholder={
                  searchType === 'plate'
                    ? 'Enter license plate (e.g., ABC123)'
                    : 'Enter citation number (e.g., CT-20231201-0001)'
                }
                className="w-full px-4 py-3 border border-gray-300 rounded-lg focus:outline-none focus:ring-2 focus:ring-blue-500"
                required
              />
            </div>
            <button
              type="submit"
              disabled={loading}
              className="px-6 py-3 bg-blue-600 text-white rounded-lg font-semibold hover:bg-blue-700 disabled:opacity-50 disabled:cursor-not-allowed flex items-center gap-2"
            >
              <Search className="w-5 h-5" />
              {loading ? 'Searching...' : 'Search'}
            </button>
          </div>
        </form>

        {error && (
          <div className="bg-red-50 border border-red-200 text-red-700 px-4 py-3 rounded-lg mb-6 flex items-center gap-2">
            <AlertCircle className="w-5 h-5" />
            {error}
          </div>
        )}

        {results.length > 0 && (
          <div className="space-y-6">
            <h2 className="text-xl font-bold text-gray-800">
              Found {results.length} citation{results.length !== 1 ? 's' : ''}
            </h2>

            {results.map((detail) => (
              <div
                key={detail.citation.citationId}
                className="border border-gray-200 rounded-lg p-6 hover:shadow-md transition-shadow"
              >
                <div className="grid md:grid-cols-2 gap-6">
                  <div>
                    <h3 className="text-lg font-bold text-gray-800 mb-4 flex items-center gap-2">
                      <FileText className="w-5 h-5" />
                      Citation Information
                    </h3>
                    <div className="space-y-2 text-sm">
                      <div>
                        <span className="font-semibold">Citation Number:</span>{' '}
                        <span className="font-mono">{detail.citation.citationNumber}</span>
                      </div>
                      <div>
                        <span className="font-semibold">Violation Type:</span>{' '}
                        {detail.citation.violationType}
                      </div>
                      <div className="flex items-center gap-2">
                        <Calendar className="w-4 h-4 text-gray-400" />
                        <span className="font-semibold">Date:</span>{' '}
                        {formatDate(detail.citation.violationDate)}
                      </div>
                      <div className="flex items-center gap-2">
                        <MapPin className="w-4 h-4 text-gray-400" />
                        <span className="font-semibold">Location:</span>{' '}
                        {detail.citation.location}
                      </div>
                      <div className="flex items-center gap-2">
                        <DollarSign className="w-4 h-4 text-gray-400" />
                        <span className="font-semibold">Fine Amount:</span>{' '}
                        {formatCurrency(detail.citation.fineAmount)}
                      </div>
                      <div className="flex items-center gap-2">
                        <DollarSign className="w-4 h-4 text-gray-400" />
                        <span className="font-semibold">Total Due:</span>{' '}
                        <span className="text-lg font-bold text-red-600">
                          {formatCurrency(detail.citation.totalDue)}
                        </span>
                      </div>
                      <div>
                        <span className="font-semibold">Status:</span>{' '}
                        <span
                          className={`px-2 py-1 rounded text-xs font-semibold ${
                            detail.citation.status === 'PAID'
                              ? 'bg-green-100 text-green-800'
                              : detail.citation.status === 'VOIDED'
                              ? 'bg-gray-100 text-gray-800'
                              : detail.citation.isOverdue
                              ? 'bg-red-100 text-red-800'
                              : 'bg-yellow-100 text-yellow-800'
                          }`}
                        >
                          {detail.citation.status}
                          {detail.citation.isOverdue && detail.citation.status === 'UNPAID'
                            ? ' (OVERDUE)'
                            : ''}
                        </span>
                      </div>
                    </div>
                  </div>

                  <div>
                    <h3 className="text-lg font-bold text-gray-800 mb-4">Vehicle Information</h3>
                    <div className="space-y-2 text-sm">
                      <div>
                        <span className="font-semibold">License Plate:</span>{' '}
                        <span className="font-mono">{detail.vehicle.licensePlate}</span>
                      </div>
                      <div>
                        <span className="font-semibold">State:</span> {detail.vehicle.state}
                      </div>
                      <div>
                        <span className="font-semibold">Vehicle:</span>{' '}
                        {detail.vehicle.make} {detail.vehicle.model}
                      </div>
                      <div>
                        <span className="font-semibold">Color:</span> {detail.vehicle.color}
                      </div>
                      <div className="pt-4 border-t mt-4">
                        <div className="font-semibold mb-2">Owner Information</div>
                        <div>{detail.vehicle.ownerName}</div>
                        <div className="text-gray-600">{detail.vehicle.ownerEmail}</div>
                        <div className="text-gray-600">{detail.vehicle.ownerPhone}</div>
                      </div>
                    </div>
                  </div>
                </div>

                {detail.citation.notes && (
                  <div className="mt-4 pt-4 border-t">
                    <span className="font-semibold text-sm">Notes:</span>
                    <p className="text-sm text-gray-600 mt-1">{detail.citation.notes}</p>
                  </div>
                )}
              </div>
            ))}
          </div>
        )}
      </div>
    </div>
  );
}
