import { Calendar, MapPin, AlertTriangle, CheckCircle, Clock } from 'lucide-react';
import type { Citation } from '../types';

interface CitationCardProps {
  citation: Citation;
  onPayClick?: (citation: Citation) => void;
  showActions?: boolean;
}

export function CitationCard({ citation, onPayClick, showActions = true }: CitationCardProps) {
  const totalAmount = citation.amount + citation.lateFee;
  
  const getStatusColor = (status: string) => {
    switch (status) {
      case 'paid':
        return 'bg-green-100 text-green-800 border-green-200';
      case 'overdue':
        return 'bg-red-100 text-red-800 border-red-200';
      case 'appealed':
        return 'bg-purple-100 text-purple-800 border-purple-200';
      default:
        return 'bg-yellow-100 text-yellow-800 border-yellow-200';
    }
  };

  const getStatusIcon = (status: string) => {
    switch (status) {
      case 'paid':
        return <CheckCircle className="w-4 h-4" />;
      case 'overdue':
        return <AlertTriangle className="w-4 h-4" />;
      default:
        return <Clock className="w-4 h-4" />;
    }
  };

  return (
    <div className="bg-white border border-gray-200 rounded-lg p-6 hover:shadow-md transition-shadow">
      <div className="flex items-start justify-between mb-4">
        <div>
          <div className="text-gray-900 mb-1">
            Citation #{citation.citationNumber}
          </div>
          <div className="text-gray-600">License Plate: {citation.licensePlate}</div>
        </div>
        <div className={`px-3 py-1 rounded-full border flex items-center gap-2 ${getStatusColor(citation.status)}`}>
          {getStatusIcon(citation.status)}
          <span className="capitalize">{citation.status}</span>
        </div>
      </div>

      <div className="grid grid-cols-2 gap-4 mb-4">
        <div>
          <div className="text-gray-600 mb-1">Violation Type</div>
          <div className="text-gray-900">{citation.violationType}</div>
        </div>
        <div>
          <div className="text-gray-600 mb-1">Amount Due</div>
          <div className="text-gray-900">
            ${totalAmount.toFixed(2)}
            {citation.lateFee > 0 && (
              <span className="text-red-600 ml-2">
                (+${citation.lateFee} late fee)
              </span>
            )}
          </div>
        </div>
      </div>

      <div className="flex items-center gap-4 mb-4 text-gray-600">
        <div className="flex items-center gap-2">
          <Calendar className="w-4 h-4" />
          {new Date(citation.date).toLocaleDateString()}
        </div>
        <div className="flex items-center gap-2">
          <MapPin className="w-4 h-4" />
          {citation.location}
        </div>
      </div>

      <div className="flex items-center justify-between pt-4 border-t border-gray-200">
        <div className="text-gray-600">
          Due Date: {new Date(citation.dueDate).toLocaleDateString()}
        </div>
        
        {showActions && citation.status !== 'paid' && onPayClick && (
          <button
            onClick={() => onPayClick(citation)}
            className="px-4 py-2 bg-blue-600 text-white rounded-lg hover:bg-blue-700"
          >
            Pay Now
          </button>
        )}
      </div>
    </div>
  );
}
