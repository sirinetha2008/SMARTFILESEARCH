import { useCallback, useEffect, useState } from 'react';
import { Menu, Search, Plus, Sun, Moon } from 'lucide-react';
import { api } from './services/api';
import type {
  AnyRecord,
  ContactRecord,
  DashboardStats,
  DocumentRecord,
  PageRoute,
} from './services/types';
import { Sidebar } from './components/Sidebar';
import { RecordModal } from './components/RecordModal';
import { RecordDetailDrawer } from './components/RecordDetailDrawer';
import { CommandPalette } from './components/CommandPalette';
import { ConfirmDialog } from './components/ConfirmDialog';
import { ToastContainer, type ToastMessage } from './components/Toast';
import { DashboardPage } from './pages/DashboardPage';
import { ContactsPage } from './pages/ContactsPage';
import { DocumentsPage } from './pages/DocumentsPage';
import { SmartSearchPage } from './pages/SmartSearchPage';
import { RecentActivityPage } from './pages/RecentActivityPage';
import { VisualizerPage } from './pages/VisualizerPage';
import { TeamPage } from './pages/TeamPage';

const PAGE_TITLES: Record<PageRoute, string> = {
  dashboard: 'Dashboard',
  contacts: 'Contacts',
  documents: 'Documents',
  search: 'Smart Search',
  activity: 'Recent Activity',
  visualizer: 'DSA Visualizer',
  team: 'Team & Tests',
};

export default function App() {
  const [page, setPage] = useState<PageRoute>('dashboard');
  const [sidebarCollapsed, setSidebarCollapsed] = useState(false);
  const [mobileNavOpen, setMobileNavOpen] = useState(false);
  const [darkMode, setDarkMode] = useState(true);
  const [paletteOpen, setPaletteOpen] = useState(false);
  const [searchSeed, setSearchSeed] = useState('');

  const [stats, setStats] = useState<DashboardStats | null>(null);
  const [statsLoading, setStatsLoading] = useState(true);
  const [refreshKey, setRefreshKey] = useState(0);

  // Modal & Drawer states
  const [modalOpen, setModalOpen] = useState(false);
  const [modalType, setModalType] = useState<'contact' | 'document'>('contact');
  const [editingContact, setEditingContact] = useState<ContactRecord | null>(null);
  const [editingDocument, setEditingDocument] = useState<DocumentRecord | null>(null);
  const [viewingRecord, setViewingRecord] = useState<AnyRecord | null>(null);

  // Confirmation dialogs
  const [deleteTarget, setDeleteTarget] = useState<AnyRecord | null>(null);
  const [confirmClearHistory, setConfirmClearHistory] = useState(false);
  const [actionBusy, setActionBusy] = useState(false);

  // Toasts
  const [toasts, setToasts] = useState<ToastMessage[]>([]);

  const pushToast = useCallback((kind: ToastMessage['kind'], text: string, undoAction?: () => void) => {
    const id = Date.now() + Math.floor(Math.random() * 1000);
    setToasts((prev) => [...prev.slice(-3), { id, kind, text, undoAction }]);
    window.setTimeout(() => {
      setToasts((prev) => prev.filter((t) => t.id !== id));
    }, undoAction ? 6500 : 4000);
  }, []);

  const bumpRefresh = useCallback(() => {
    setRefreshKey((k) => k + 1);
  }, []);

  // Theme class sync on <html>
  useEffect(() => {
    const root = document.documentElement;
    if (darkMode) root.classList.add('dark');
    else root.classList.remove('dark');
  }, [darkMode]);

  // Keyboard shortcut: Ctrl+K / Cmd+K
  useEffect(() => {
    const onKeyDown = (e: KeyboardEvent) => {
      if ((e.ctrlKey || e.metaKey) && e.key.toLowerCase() === 'k') {
        e.preventDefault();
        setPaletteOpen((open) => !open);
      }
    };
    window.addEventListener('keydown', onKeyDown);
    return () => window.removeEventListener('keydown', onKeyDown);
  }, []);

  // Load live dashboard stats from C++ backend
  useEffect(() => {
    let active = true;
    const loadStats = async () => {
      setStatsLoading(true);
      try {
        const res = await api.getStats();
        if (active) setStats(res.data);
      } catch (err) {
        if (active) pushToast('error', err instanceof Error ? err.message : 'Unable to reach C++17 backend.');
      } finally {
        if (active) setStatsLoading(false);
      }
    };
    loadStats();
    return () => {
      active = false;
    };
  }, [refreshKey, pushToast]);

  const handleOpenRecordById = async (id: string) => {
    try {
      const res = await api.getRecord(id, true);
      setViewingRecord(res.data);
      bumpRefresh();
    } catch (err) {
      pushToast('error', err instanceof Error ? err.message : 'Record not found.');
    }
  };

  const handleUndoDelete = async () => {
    try {
      const res = await api.undoDelete();
      pushToast('success', res.message || 'Record restored from Undo Stack.');
      bumpRefresh();
    } catch (err) {
      pushToast('error', err instanceof Error ? err.message : 'Undo failed.');
    }
  };

  const handleConfirmDelete = async () => {
    if (!deleteTarget) return;
    setActionBusy(true);
    try {
      if (deleteTarget.type === 'contact') {
        await api.deleteContact(deleteTarget.id);
      } else {
        await api.deleteDocument(deleteTarget.id);
      }
      if (viewingRecord?.id === deleteTarget.id) setViewingRecord(null);
      pushToast(
        'info',
        `Deleted ${deleteTarget.name} (${deleteTarget.id}).`,
        () => {
          void handleUndoDelete();
        }
      );
      setDeleteTarget(null);
      bumpRefresh();
    } catch (err) {
      pushToast('error', err instanceof Error ? err.message : 'Delete failed.');
    } finally {
      setActionBusy(false);
    }
  };

  const handleConfirmClearHistory = async () => {
    setActionBusy(true);
    try {
      await api.clearHistory();
      pushToast('success', 'Recently accessed history cleared.');
      setConfirmClearHistory(false);
      bumpRefresh();
    } catch (err) {
      pushToast('error', err instanceof Error ? err.message : 'Failed to clear history.');
    } finally {
      setActionBusy(false);
    }
  };

  const openNewModal = (type: 'contact' | 'document') => {
    setEditingContact(null);
    setEditingDocument(null);
    setModalType(type);
    setModalOpen(true);
  };

  const openEditRecord = (record: AnyRecord) => {
    setViewingRecord(null);
    if (record.type === 'contact') {
      setEditingContact(record);
      setEditingDocument(null);
      setModalType('contact');
    } else {
      setEditingDocument(record);
      setEditingContact(null);
      setModalType('document');
    }
    setModalOpen(true);
  };

  return (
    <div className="min-h-screen flex bg-[#F8F8F8] dark:bg-[#141414] text-neutral-900 dark:text-[#F5F5F5] transition-colors duration-200">
      <Sidebar
        active={page}
        collapsed={sidebarCollapsed}
        mobileOpen={mobileNavOpen}
        onNavigate={setPage}
        onToggleCollapse={() => setSidebarCollapsed((c) => !c)}
        onCloseMobile={() => setMobileNavOpen(false)}
      />

      <div className="flex-1 flex flex-col min-w-0">
        {/* Top Bar */}
        <header className="sticky top-0 z-30 h-16 px-4 sm:px-8 border-b border-neutral-200 dark:border-white/10 bg-[#F8F8F8]/90 dark:bg-[#141414]/90 backdrop-blur-md flex items-center justify-between gap-4">
          <div className="flex items-center gap-3 min-w-0">
            <button
              onClick={() => setMobileNavOpen(true)}
              aria-label="Open menu"
              className="lg:hidden p-2 rounded-lg text-neutral-600 dark:text-neutral-300 hover:bg-neutral-200 dark:hover:bg-white/10 cursor-pointer"
            >
              <Menu className="w-5 h-5" />
            </button>
            <div className="text-sm font-semibold text-neutral-900 dark:text-[#F5F5F5] truncate whitespace-nowrap">
              {PAGE_TITLES[page]}
            </div>
          </div>

          <div className="flex items-center gap-2.5 shrink-0">
            <button
              onClick={() => setPaletteOpen(true)}
              className="inline-flex items-center gap-2.5 px-3 sm:px-4 h-9 rounded-lg border border-neutral-300 dark:border-white/12 bg-white dark:bg-[#1E1E1E] text-xs text-neutral-500 dark:text-[#A3A3A3] hover:border-[#E50914] transition-colors whitespace-nowrap shrink-0 cursor-pointer"
            >
              <Search className="w-3.5 h-3.5 text-[#E50914]" />
              <span className="hidden sm:inline">Quick search…</span>
              <kbd className="hidden md:inline font-mono text-[10px] px-1.5 py-0.5 rounded bg-neutral-100 dark:bg-white/10 text-neutral-600 dark:text-neutral-300">
                Ctrl K
              </kbd>
            </button>

            <button
              onClick={() => setDarkMode((d) => !d)}
              aria-label={darkMode ? 'Switch to light mode' : 'Switch to dark mode'}
              title={darkMode ? 'Light mode' : 'Dark mode'}
              className="p-2 h-9 w-9 rounded-lg border border-neutral-300 dark:border-white/12 bg-white dark:bg-[#1E1E1E] text-neutral-600 dark:text-[#A3A3A3] hover:text-neutral-900 dark:hover:text-white transition-colors flex items-center justify-center cursor-pointer"
            >
              {darkMode ? <Sun className="w-4 h-4" /> : <Moon className="w-4 h-4" />}
            </button>

            <button
              onClick={() => openNewModal(page === 'documents' ? 'document' : 'contact')}
              className="inline-flex items-center gap-1.5 px-3.5 h-9 rounded-lg bg-[#E50914] hover:bg-[#F40612] text-white text-xs font-semibold transition-colors whitespace-nowrap shrink-0 cursor-pointer"
            >
              <Plus className="w-4 h-4" />
              <span className="hidden sm:inline">New Record</span>
            </button>
          </div>
        </header>

        {/* Main Content Viewport */}
        <main className="flex-1 w-full max-w-[1380px] mx-auto px-4 sm:px-8 py-6 sm:py-8">
          {page === 'dashboard' && (
            <DashboardPage
              stats={stats}
              loading={statsLoading}
              onNavigate={setPage}
              onOpenNew={openNewModal}
              onSelectId={handleOpenRecordById}
            />
          )}
          {page === 'contacts' && (
            <ContactsPage
              refreshKey={refreshKey}
              onAdd={() => openNewModal('contact')}
              onEdit={(c) => openEditRecord(c)}
              onDelete={(c) => setDeleteTarget(c)}
              onView={handleOpenRecordById}
              onToast={pushToast}
            />
          )}
          {page === 'documents' && (
            <DocumentsPage
              refreshKey={refreshKey}
              onAdd={() => openNewModal('document')}
              onEdit={(d) => openEditRecord(d)}
              onDelete={(d) => setDeleteTarget(d)}
              onView={handleOpenRecordById}
              onToast={pushToast}
            />
          )}
          {page === 'search' && (
            <SmartSearchPage initialQuery={searchSeed} onSelectId={handleOpenRecordById} />
          )}
          {page === 'activity' && (
            <RecentActivityPage
              refreshKey={refreshKey}
              onSelectId={handleOpenRecordById}
              onRequestClearHistory={() => setConfirmClearHistory(true)}
              onUndoDelete={() => void handleUndoDelete()}
            />
          )}
          {page === 'visualizer' && (
            <VisualizerPage
              refreshKey={refreshKey}
              onSelectId={handleOpenRecordById}
              onUndo={() => void handleUndoDelete()}
            />
          )}
          {page === 'team' && <TeamPage />}
        </main>
      </div>

      {/* Overlays */}
      <CommandPalette
        open={paletteOpen}
        onClose={() => setPaletteOpen(false)}
        onSelectRecord={(rec) => {
          void handleOpenRecordById(rec.id);
        }}
        onOpenSearchPage={(q) => {
          setSearchSeed(q);
          setPage('search');
        }}
      />

      <RecordModal
        open={modalOpen}
        initialType={modalType}
        editingContact={editingContact}
        editingDocument={editingDocument}
        onClose={() => setModalOpen(false)}
        onSaved={(msg) => {
          pushToast('success', msg);
          bumpRefresh();
        }}
      />

      <RecordDetailDrawer
        record={viewingRecord}
        onClose={() => setViewingRecord(null)}
        onEdit={openEditRecord}
        onDelete={(rec) => setDeleteTarget(rec)}
      />

      <ConfirmDialog
        open={Boolean(deleteTarget)}
        title={`Delete ${deleteTarget?.type === 'contact' ? 'contact' : 'document'}?`}
        description={`Remove "${deleteTarget?.name}" (${deleteTarget?.id}) from Hash Table, AVL Tree, BST, and History? You can immediately restore it from the Undo Stack.`}
        confirmLabel="Delete Record"
        busy={actionBusy}
        onConfirm={() => void handleConfirmDelete()}
        onCancel={() => setDeleteTarget(null)}
      />

      <ConfirmDialog
        open={confirmClearHistory}
        title="Clear recently accessed history?"
        description="This empties the Doubly Linked List of recently accessed records and saves the change to history.json. Your contacts, documents, and access counts remain intact."
        confirmLabel="Clear History"
        busy={actionBusy}
        onConfirm={() => void handleConfirmClearHistory()}
        onCancel={() => setConfirmClearHistory(false)}
      />

      <ToastContainer
        toasts={toasts}
        onDismiss={(id) => setToasts((prev) => prev.filter((t) => t.id !== id))}
      />
    </div>
  );
}
