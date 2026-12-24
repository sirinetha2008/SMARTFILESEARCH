import {
  LayoutDashboard,
  Users,
  FileText,
  Search,
  History,
  Network,
  UsersRound,
  PanelLeftClose,
  PanelLeftOpen,
  X,
} from 'lucide-react';
import type { PageRoute } from '../services/types';

interface Props {
  active: PageRoute;
  collapsed: boolean;
  mobileOpen: boolean;
  onNavigate: (page: PageRoute) => void;
  onToggleCollapse: () => void;
  onCloseMobile: () => void;
}

const NAV_ITEMS: Array<{ id: PageRoute; label: string; icon: typeof LayoutDashboard }> = [
  { id: 'dashboard', label: 'Dashboard', icon: LayoutDashboard },
  { id: 'contacts', label: 'Contacts', icon: Users },
  { id: 'documents', label: 'Documents', icon: FileText },
  { id: 'search', label: 'Smart Search', icon: Search },
  { id: 'activity', label: 'Recent Activity', icon: History },
  { id: 'visualizer', label: 'DSA Visualizer', icon: Network },
  { id: 'team', label: 'Team & Tests', icon: UsersRound },
];

export function Sidebar({
  active,
  collapsed,
  mobileOpen,
  onNavigate,
  onToggleCollapse,
  onCloseMobile,
}: Props) {
  const renderNav = (isMobile: boolean) => (
    <div className="flex flex-col h-full">
      <div className={`flex items-center ${collapsed && !isMobile ? 'justify-center px-2' : 'justify-between px-5'} h-16 border-b border-neutral-200 dark:border-white/10 shrink-0`}>
        <button
          onClick={() => {
            onNavigate('dashboard');
            if (isMobile) onCloseMobile();
          }}
          className="flex items-center gap-2.5 cursor-pointer whitespace-nowrap shrink-0"
        >
          <span className="font-display text-2xl font-extrabold tracking-wider text-[#E50914] leading-none">
            {collapsed && !isMobile ? 'SI' : 'SMARTINDEX'}
          </span>
        </button>
        {isMobile && (
          <button
            onClick={onCloseMobile}
            aria-label="Close navigation"
            className="p-1.5 text-neutral-500 hover:text-neutral-900 dark:hover:text-white cursor-pointer"
          >
            <X className="w-5 h-5" />
          </button>
        )}
      </div>

      <nav className="flex-1 overflow-y-auto py-4 px-2.5 flex flex-col gap-1">
        {NAV_ITEMS.map((item) => {
          const Icon = item.icon;
          const isActive = active === item.id;
          return (
            <button
              key={item.id}
              onClick={() => {
                onNavigate(item.id);
                if (isMobile) onCloseMobile();
              }}
              title={collapsed && !isMobile ? item.label : undefined}
              className={`group flex items-center ${
                collapsed && !isMobile ? 'justify-center px-0' : 'px-3.5'
              } h-10 rounded-lg text-sm font-medium transition-colors whitespace-nowrap shrink-0 cursor-pointer ${
                isActive
                  ? 'bg-[#E50914] text-white'
                  : 'text-neutral-600 dark:text-[#A3A3A3] hover:text-neutral-950 dark:hover:text-white hover:bg-neutral-100 dark:hover:bg-white/6'
              }`}
            >
              <Icon className="w-[18px] h-[18px] shrink-0" />
              {(!collapsed || isMobile) && <span className="ml-3 truncate">{item.label}</span>}
            </button>
          );
        })}
      </nav>

      {!isMobile && (
        <div className="p-3 border-t border-neutral-200 dark:border-white/10 shrink-0">
          {!collapsed && (
            <div className="px-2 pb-2.5 text-xs text-neutral-500 dark:text-neutral-500 leading-relaxed">
              Group 10 · Aurora University
            </div>
          )}
          <button
            onClick={onToggleCollapse}
            className={`w-full flex items-center ${
              collapsed ? 'justify-center' : 'justify-between px-2.5'
            } h-9 rounded-lg text-xs font-medium text-neutral-500 dark:text-[#A3A3A3] hover:text-neutral-900 dark:hover:text-white hover:bg-neutral-100 dark:hover:bg-white/6 transition-colors cursor-pointer`}
            title={collapsed ? 'Expand sidebar' : 'Collapse sidebar'}
          >
            {!collapsed && <span>Collapse sidebar</span>}
            {collapsed ? <PanelLeftOpen className="w-4 h-4" /> : <PanelLeftClose className="w-4 h-4" />}
          </button>
        </div>
      )}
    </div>
  );

  return (
    <>
      {/* Desktop collapsible sidebar */}
      <aside
        className={`hidden lg:flex flex-col shrink-0 border-r border-neutral-200 dark:border-white/10 bg-white dark:bg-[#0D0D0D] transition-[width] duration-200 ease-out ${
          collapsed ? 'w-[72px]' : 'w-[240px]'
        }`}
      >
        {renderNav(false)}
      </aside>

      {/* Mobile slide-over drawer */}
      {mobileOpen && (
        <div className="fixed inset-0 z-[80] lg:hidden flex">
          <div className="fixed inset-0 bg-black/70 backdrop-blur-xs" onClick={onCloseMobile} />
          <aside className="relative z-10 w-[260px] max-w-[82vw] h-full bg-white dark:bg-[#0D0D0D] border-r border-neutral-200 dark:border-white/10 shadow-2xl">
            {renderNav(true)}
          </aside>
        </div>
      )}
    </>
  );
}
