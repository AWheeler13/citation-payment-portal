import { useState } from 'react';
import { Header } from './components/Header';
import { SearchCitations } from './components/SearchCitations';
import { AllCitations } from './components/AllCitations';
import { Appeals } from './components/Appeals';
import { Reports } from './components/Reports';
import { Login } from './components/Login';

export default function App() {
  const [activeTab, setActiveTab] = useState('search');
  const [isAdmin, setIsAdmin] = useState(false);


  const handleLogin = async (employeeId: string, password: string): Promise<boolean> => {
    try {
      const response = await fetch('/api/auth/login', {
        method: 'POST',
        headers: {
          'Content-Type': 'application/json',
        },
        body: JSON.stringify({ employeeId, password }),
      });

      const json = await response.json();

      if (response.ok && json.success) {
        setIsAdmin(true);
        setActiveTab('citations'); // Redirect to All Citations after login
        return true;
      }
      return false;
    } catch (error) {
      console.error('Login failed:', error);
      return false;
    }
  };

  const handleLogout = () => {
    setIsAdmin(false);
    setActiveTab('search'); // Redirect to search after logout
  };

  return (
    <div className="min-h-screen bg-gray-50">
      <Header
        activeTab={activeTab}
        onTabChange={setActiveTab}
        isAdmin={isAdmin}
        onLogout={handleLogout}
      />

      <main
        className="py-8 px-4 sm:px-6 lg:px-8 bg-cover bg-center bg-fixed relative"
        style={{
          backgroundImage: 'url(/images/background.jpg)',
          backgroundSize: 'cover',
          backgroundPosition: 'center',
          backgroundAttachment: 'fixed'
        }}
      >
        <div className="absolute inset-0"></div>
        <div className="relative z-10">
        {activeTab === 'search' && <SearchCitations isAdmin={isAdmin} />}
        {activeTab === 'login' && <Login onLogin={handleLogin} />}
        {activeTab === 'citations' && isAdmin && <AllCitations />}
        {activeTab === 'appeals' && <Appeals isAdmin={isAdmin} />}
        {activeTab === 'reports' && isAdmin && <Reports />}

        {/* Show access denied for admin-only tabs when not logged in */}
        {(activeTab === 'citations' || activeTab === 'reports') && !isAdmin && (
          <div className="max-w-4xl mx-auto">
            <div className="bg-yellow-50 border border-yellow-200 rounded-lg p-8 text-center">
              <h3 className="text-xl text-gray-900 mb-2">Administrator Access Required</h3>
              <p className="text-gray-600 mb-4">
                This section is restricted to administrators only. Please log in to access.
              </p>
              <button
                onClick={() => setActiveTab('login')}
                className="px-6 py-2 bg-blue-600 text-white rounded-lg hover:bg-blue-700"
              >
                Go to Login
              </button>
            </div>
          </div>
        )}
        </div>
      </main>

      <footer className="bg-white border-t border-gray-200">
        <div className="max-w-7xl mx-auto px-4 sm:px-6 lg:px-8 py-8">
          <div className="flex flex-col md:flex-row justify-between items-center gap-4">
            <div className="text-gray-600">
              © 2025 Parking Citation Management System. All rights reserved.
            </div>
            <div className="flex gap-6 text-gray-600">
              <a href="#" className="hover:text-blue-600">Privacy Policy</a>
              <a href="#" className="hover:text-blue-600">Terms of Service</a>
              <a href="#" className="hover:text-blue-600">Contact Support</a>
            </div>
          </div>
        </div>
      </footer>
    </div>
  );
}
