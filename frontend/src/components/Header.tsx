import { Search, FileText, Shield, LogIn, LogOut, User } from 'lucide-react';

interface HeaderProps {
  activeTab: string;
  onTabChange: (tab: string) => void;
  isAdmin: boolean;
  onLogout: () => void;
}

export function Header({ activeTab, onTabChange, isAdmin, onLogout }: HeaderProps) {
  const publicTabs = [
    { id: 'search', label: 'Search Citations', icon: Search },
    { id: 'appeals', label: 'Appeals', icon: Shield },
  ];

  const adminTabs = [
    { id: 'citations', label: 'All Citations', icon: FileText },
    // { id: 'reports', label: 'Reports', icon: TrendingUp },
  ];

  const tabs = isAdmin ? [...publicTabs, ...adminTabs] : publicTabs;

  return (
    <header className="bg-white border-b border-gray-200">
      <div className="max-w-7xl mx-auto px-4 sm:px-6 lg:px-8">
        <div className="flex items-center justify-between h-16">
          <div className="flex items-center gap-3">
            <img
              src="/images/logo.png"
              alt="Logo"
              className="w-12 h-12 object-contain"
            />
            <div>
              <div className="text-gray-900">Parking Citation</div>
              <div className="text-sm text-gray-600">Management System</div>
            </div>
          </div>

          <div className="flex items-center gap-4">
            {isAdmin && (
              <div className="flex items-center gap-2 px-3 py-1 bg-blue-50 text-blue-700 rounded-lg">
                <User className="w-4 h-4" />
                <span className="text-sm font-medium">Administrator</span>
              </div>
            )}

            {isAdmin ? (
              <button
                onClick={onLogout}
                className="flex items-center gap-2 px-4 py-2 bg-gray-100 text-gray-700 rounded-lg hover:bg-gray-200 transition-colors"
              >
                <LogOut className="w-4 h-4" />
                Logout
              </button>
            ) : (
              <button
                onClick={() => onTabChange('login')}
                className="flex items-center gap-2 px-4 py-2 bg-blue-600 text-white rounded-lg hover:bg-blue-700 transition-colors"
              >
                <LogIn className="w-4 h-4" />
                Admin Login
              </button>
            )}
          </div>
        </div>

        <nav className="flex gap-1 -mb-px">
          {tabs.map((tab) => {
            const Icon = tab.icon;
            return (
              <button
                key={tab.id}
                onClick={() => onTabChange(tab.id)}
                className={`flex items-center gap-2 px-4 py-3 border-b-2 transition-colors ${
                  activeTab === tab.id
                    ? 'border-blue-600 text-blue-600'
                    : 'border-transparent text-gray-600 hover:text-gray-900 hover:border-gray-300'
                }`}
              >
                <Icon className="w-4 h-4" />
                {tab.label}
              </button>
            );
          })}
        </nav>
      </div>
    </header>
  );
}
