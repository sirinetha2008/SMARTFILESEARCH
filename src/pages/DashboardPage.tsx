import { Search, Plus, User, FileText, ArrowRight, AlertTriangle } from 'lucide-react';
import type { DashboardStats, PageRoute } from '../services/types';
import { formatDateShort } from '../services/api';

interface Props {
  stats: DashboardStats | null;
  loading: boolean;
  onNavigate: (page: PageRoute) => void;
  onOpenNew: (type: 'contact' | 'document') => void;
  onSelectId: (id: string) => void;
}

export function DashboardPage({ stats, loading, onNavigate, onOpenNew, onSelectId }: Props) {
  if (loading && !stats) {
    return (
      <div className="space-y-6 animate-pulse">
        <div className="h-64 rounded-2xl bg-neutral-200 dark:bg-white/6" />
        <div className="grid grid-cols-2 lg:grid-cols-4 gap-4">
          {[1, 2, 3, 4].map((i) => (
            <div key={i} className="h-24 rounded-xl bg-neutral-200 dark:bg-white/6" />
          ))}
        </div>
      </div>
    );
  }

  return (
    <div className="space-y-10 page-enter">
      {/* Netflix-inspired Cinematic Hero */}
      <section className="relative overflow-hidden rounded-2xl bg-[#141414] border border-neutral-200 dark:border-white/10 min-h-[270px] flex items-end">
        <img
          src="/src/assets/images/smartindex_hero_backdrop_1798085785385.jpg"
          alt="SmartIndex obsidian vault architecture"
          referrerPolicy="no-referrer"
          className="absolute inset-0 w-full h-full object-cover object-center"
        />
        <div className="absolute inset-0 bg-gradient-to-r from-[#0A0A0A]/95 via-[#0A0A0A]/75 to-transparent" />
        <div className="relative z-10 max-w-2xl p-7 sm:p-10">
          <div className="text-xs font-medium text-[#E50914] tracking-wide mb-2">
            Group 10 · Advanced Data Structures & Algorithms
          </div>
          <h1 className="font-display text-4xl sm:text-5xl font-bold tracking-tight text-white leading-[1.02] text-balance">
            Every contact and document, indexed in microseconds.
          </h1>
          <p className="mt-3 text-sm sm:text-base text-neutral-300 max-w-xl leading-relaxed">
            Powered by custom C++17 Hash Tables, a self-balancing AVL Tree, a Binary Search Tree, and a Doubly Linked List history engine.
          </p>
          <div className="mt-6 flex flex-wrap items-center gap-3">
            <button
              onClick={() => onNavigate('search')}
              className="inline-flex items-center gap-2 px-5 py-2.5 rounded-lg bg-[#E50914] hover:bg-[#F40612] text-white text-sm font-semibold transition-colors whitespace-nowrap shrink-0 cursor-pointer"
            >
              <Search className="w-4 h-4" />
              Open Smart Search
            </button>
            <button
              onClick={() => onOpenNew('contact')}
              className="inline-flex items-center gap-2 px-5 py-2.5 rounded-lg bg-white/12 hover:bg-white/20 text-white text-sm font-semibold backdrop-blur-xs transition-colors whitespace-nowrap shrink-0 cursor-pointer"
            >
              <Plus className="w-4 h-4" />
              Add Record
            </button>
          </div>
        </div>
      </section>

      {/* Primary KPI Strip */}
      <section className="grid grid-cols-2 lg:grid-cols-4 divide-y lg:divide-y-0 lg:divide-x divide-neutral-200 dark:divide-white/10 rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818]">
        <div className="p-5 sm:p-6">
          <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">Total Contacts</div>
          <div className="mt-2 text-3xl font-semibold font-mono tabular-nums text-neutral-900 dark:text-[#F5F5F5]">
            {stats?.totalContacts ?? 0}
          </div>
          <button
            onClick={() => onNavigate('contacts')}
            className="mt-2 inline-flex items-center gap-1 text-xs font-medium text-[#E50914] hover:underline cursor-pointer"
          >
            Browse contacts <ArrowRight className="w-3 h-3" />
          </button>
        </div>

        <div className="p-5 sm:p-6">
          <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">Indexed Documents</div>
          <div className="mt-2 text-3xl font-semibold font-mono tabular-nums text-neutral-900 dark:text-[#F5F5F5]">
            {stats?.totalDocuments ?? 0}
          </div>
          <button
            onClick={() => onNavigate('documents')}
            className="mt-2 inline-flex items-center gap-1 text-xs font-medium text-[#E50914] hover:underline cursor-pointer"
          >
            Browse documents <ArrowRight className="w-3 h-3" />
          </button>
        </div>

        <div className="p-5 sm:p-6">
          <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">Searches Executed</div>
          <div className="mt-2 text-3xl font-semibold font-mono tabular-nums text-neutral-900 dark:text-[#F5F5F5]">
            {stats?.totalSearches ?? 0}
          </div>
          <div className="mt-2 text-xs text-neutral-500 dark:text-[#A3A3A3] font-mono tabular-nums truncate">
            Last: {(stats?.lastSearchMicros ?? 0).toFixed(1)} µs · {stats?.lastSearchStructure || 'Hash Table'}
          </div>
        </div>

        <div className="p-5 sm:p-6">
          <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">Duplicates Blocked</div>
          <div className="mt-2 text-3xl font-semibold font-mono tabular-nums text-neutral-900 dark:text-[#F5F5F5]">
            {stats?.duplicateBlocks ?? 0}
          </div>
          <div className="mt-2 text-xs text-neutral-500 dark:text-[#A3A3A3] font-mono tabular-nums">
            AVL h={stats?.avlHeight ?? 0} · BST h={stats?.bstHeight ?? 0}
          </div>
        </div>
      </section>

      {/* Horizontal Shelf: Frequently Accessed (Max-Heap) */}
      <section>
        <div className="flex items-baseline justify-between gap-4 mb-4">
          <h2 className="text-lg font-semibold text-neutral-900 dark:text-[#F5F5F5]">
            Frequently Accessed
          </h2>
          <button
            onClick={() => onNavigate('activity')}
            className="text-xs font-medium text-neutral-500 dark:text-[#A3A3A3] hover:text-[#E50914] transition-colors whitespace-nowrap shrink-0 cursor-pointer"
          >
            View Max-Heap ranking
          </button>
        </div>

        <div className="flex gap-4 overflow-x-auto shelf-scroll pb-3">
          {(stats?.frequentlyAccessed ?? []).length === 0 ? (
            <div className="w-full py-10 text-center text-sm text-neutral-500 dark:text-[#A3A3A3] rounded-xl border border-neutral-200 dark:border-white/10">
              Open records to build your frequently accessed shelf.
            </div>
          ) : (
            stats!.frequentlyAccessed.map((item, idx) => (
              <button
                key={item.recordId}
                onClick={() => onSelectId(item.recordId)}
                className="group text-left w-64 shrink-0 p-5 rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] hover:border-[#E50914] hover:-translate-y-0.5 transition-all duration-200 cursor-pointer"
              >
                <div className="flex items-center justify-between text-xs text-neutral-500 dark:text-[#A3A3A3] font-mono tabular-nums">
                  <span>Top {idx + 1} · {item.recordId}</span>
                  <span className="text-[#E50914] font-semibold">{item.accessCount}×</span>
                </div>
                <div className="mt-4 flex items-center gap-2.5">
                  <div className="p-2 rounded-lg bg-neutral-100 dark:bg-white/6 text-[#E50914] shrink-0">
                    {item.recordType === 'contact' ? <User className="w-4 h-4" /> : <FileText className="w-4 h-4" />}
                  </div>
                  <div className="min-w-0">
                    <div className="text-sm font-semibold text-neutral-900 dark:text-[#F5F5F5] truncate group-hover:text-[#E50914] transition-colors">
                      {item.label}
                    </div>
                    <div className="text-xs text-neutral-500 dark:text-[#A3A3A3] capitalize">
                      {item.recordType}
                    </div>
                  </div>
                </div>
              </button>
            ))
          )}
        </div>
      </section>

      {/* Two-Column Split: Recently Added + Duplicate Alerts */}
      <section className="grid grid-cols-1 lg:grid-cols-5 gap-6">
        <div className="lg:col-span-3">
          <div className="flex items-baseline justify-between mb-3">
            <h2 className="text-lg font-semibold text-neutral-900 dark:text-[#F5F5F5]">Recently Added</h2>
            <button
              onClick={() => onNavigate('activity')}
              className="text-xs font-medium text-neutral-500 dark:text-[#A3A3A3] hover:text-[#E50914] cursor-pointer"
            >
              See all
            </button>
          </div>
          <div className="rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] divide-y divide-neutral-200 dark:divide-white/8">
            {(stats?.recentlyAdded ?? []).map((entry) => (
              <button
                key={`${entry.recordId}-${entry.timestamp}`}
                onClick={() => onSelectId(entry.recordId)}
                className="w-full flex items-center justify-between gap-4 px-5 py-3.5 text-left hover:bg-neutral-50 dark:hover:bg-white/4 transition-colors cursor-pointer"
              >
                <div className="flex items-center gap-3 min-w-0">
                  {entry.recordType === 'contact' ? (
                    <User className="w-4 h-4 text-[#E50914] shrink-0" />
                  ) : (
                    <FileText className="w-4 h-4 text-[#E50914] shrink-0" />
                  )}
                  <div className="min-w-0">
                    <div className="text-sm font-medium text-neutral-900 dark:text-[#F5F5F5] truncate">
                      {entry.label}
                    </div>
                    <div className="text-xs text-neutral-500 dark:text-[#A3A3A3] font-mono tabular-nums">
                      {entry.recordId} · {entry.recordType}
                    </div>
                  </div>
                </div>
                <span className="text-xs font-mono tabular-nums text-neutral-500 dark:text-[#A3A3A3] shrink-0">
                  {formatDateShort(entry.timestamp)}
                </span>
              </button>
            ))}
          </div>
        </div>

        <div className="lg:col-span-2">
          <h2 className="text-lg font-semibold text-neutral-900 dark:text-[#F5F5F5] mb-3">
            Integrity & Duplicate Alerts
          </h2>
          <div className="rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] p-5 space-y-4">
            <div className="flex items-start gap-3">
              <div className={`p-2 rounded-lg shrink-0 ${(stats?.duplicateAlertCount ?? 0) > 0 ? 'bg-[#E50914]/15 text-[#E50914]' : 'bg-[#22C55E]/15 text-[#22C55E]'}`}>
                <AlertTriangle className="w-4 h-4" />
              </div>
              <div>
                <div className="text-sm font-semibold text-neutral-900 dark:text-[#F5F5F5]">
                  {(stats?.duplicateAlertCount ?? 0) === 0
                    ? 'Zero duplicate phones or emails'
                    : `${stats?.duplicateAlertCount} duplicate conflict(s)`}
                </div>
                <p className="mt-1 text-xs text-neutral-500 dark:text-[#A3A3A3] leading-relaxed">
                  Hash Table enforces unique phone numbers and email addresses on every create and update in O(1) average time.
                </p>
              </div>
            </div>

            {(stats?.duplicateNameAlerts ?? []).length > 0 && (
              <div className="pt-4 border-t border-neutral-200 dark:border-white/8">
                <div className="text-xs font-semibold text-neutral-700 dark:text-neutral-200 mb-2">
                  Identical Names Indexed in AVL Nodes
                </div>
                {stats!.duplicateNameAlerts.map((dn, i) => (
                  <div key={`${dn.name}-${i}`} className="text-xs text-neutral-500 dark:text-[#A3A3A3] leading-relaxed">
                    <span className="font-medium text-neutral-900 dark:text-[#F5F5F5]">{dn.name}</span> ·{' '}
                    <span className="font-mono">{dn.ids}</span> — stored safely inside one AVL node ID list.
                  </div>
                ))}
              </div>
            )}

            <div className="pt-4 border-t border-neutral-200 dark:border-white/8 grid grid-cols-2 gap-3 text-xs">
              <div>
                <div className="text-neutral-500 dark:text-[#A3A3A3]">AVL Rotations</div>
                <div className="mt-0.5 font-mono tabular-nums font-semibold text-neutral-900 dark:text-[#F5F5F5]">
                  {stats?.avlRotations ?? 0} · {stats?.avlBalanced ? 'Balanced' : 'Unbalanced'}
                </div>
              </div>
              <div>
                <div className="text-neutral-500 dark:text-[#A3A3A3]">BST Ordering</div>
                <div className="mt-0.5 font-mono tabular-nums font-semibold text-neutral-900 dark:text-[#F5F5F5]">
                  {stats?.bstValid ? 'Valid BST' : 'Invalid'}
                </div>
              </div>
            </div>
          </div>
        </div>
      </section>
    </div>
  );
}
