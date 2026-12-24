import { useEffect, useState } from 'react';
import { Trash2, Undo2, User, FileText, Clock } from 'lucide-react';
import { api, formatDateTime } from '../services/api';
import type { FrequentEntry, HistoryEntry, UndoItem } from '../services/types';

interface Props {
  refreshKey: number;
  onSelectId: (id: string) => void;
  onRequestClearHistory: () => void;
  onUndoDelete: () => void;
}

export function RecentActivityPage({ refreshKey, onSelectId, onRequestClearHistory, onUndoDelete }: Props) {
  const [accessed, setAccessed] = useState<HistoryEntry[]>([]);
  const [added, setAdded] = useState<HistoryEntry[]>([]);
  const [frequent, setFrequent] = useState<FrequentEntry[]>([]);
  const [undoStack, setUndoStack] = useState<UndoItem[]>([]);
  const [loading, setLoading] = useState(true);

  useEffect(() => {
    let active = true;
    const load = async () => {
      setLoading(true);
      try {
        const [recRes, freqRes] = await Promise.all([api.getRecentHistory(20), api.getFrequentHistory(12)]);
        if (!active) return;
        setAccessed(recRes.data.recentlyAccessed);
        setAdded(recRes.data.recentlyAdded);
        setUndoStack(recRes.data.undoStack);
        setFrequent(freqRes.data.records);
      } finally {
        if (active) setLoading(false);
      }
    };
    load();
    return () => {
      active = false;
    };
  }, [refreshKey]);

  const maxFreq = Math.max(1, ...frequent.map((f) => f.accessCount));

  return (
    <div className="space-y-8 page-enter">
      <div className="flex flex-wrap items-center justify-between gap-4">
        <div>
          <h1 className="font-display text-3xl font-bold tracking-tight text-neutral-900 dark:text-[#F5F5F5]">
            Recent Activity & History
          </h1>
          <p className="text-sm text-neutral-500 dark:text-[#A3A3A3]">
            Powered by Doubly Linked Lists (LRU access order), a binary Max-Heap (frequency ranking), and a LIFO Undo Stack
          </p>
        </div>

        <div className="flex items-center gap-2">
          {undoStack.length > 0 && (
            <button
              onClick={onUndoDelete}
              className="inline-flex items-center gap-1.5 px-3.5 py-2 text-xs font-semibold rounded-lg border border-[#E50914]/50 text-[#E50914] hover:bg-[#E50914] hover:text-white transition-colors cursor-pointer"
            >
              <Undo2 className="w-4 h-4" />
              Undo Delete ({undoStack.length})
            </button>
          )}
          <button
            onClick={onRequestClearHistory}
            disabled={accessed.length === 0}
            className="inline-flex items-center gap-1.5 px-3.5 py-2 text-xs font-medium rounded-lg border border-neutral-300 dark:border-white/12 text-neutral-700 dark:text-neutral-200 hover:border-[#E50914] hover:text-[#E50914] transition-colors cursor-pointer disabled:opacity-40"
          >
            <Trash2 className="w-4 h-4" />
            Clear Access History
          </button>
        </div>
      </div>

      {loading ? (
        <div className="py-12 text-center text-sm text-neutral-500">Loading history from C++ backend…</div>
      ) : (
        <div className="grid grid-cols-1 lg:grid-cols-3 gap-6">
          {/* Recently Accessed */}
          <section className="space-y-3">
            <h2 className="text-base font-semibold text-neutral-900 dark:text-[#F5F5F5]">
              Recently Accessed (LRU)
            </h2>
            <div className="rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] divide-y divide-neutral-200 dark:divide-white/8">
              {accessed.length === 0 ? (
                <div className="p-8 text-center text-sm text-neutral-500 dark:text-[#A3A3A3]">
                  <Clock className="w-6 h-6 mx-auto mb-2 text-neutral-400" />
                  No access history recorded.
                </div>
              ) : (
                accessed.map((item, idx) => (
                  <button
                    key={`${item.recordId}-${idx}`}
                    onClick={() => onSelectId(item.recordId)}
                    className="w-full flex items-center gap-3 p-4 text-left hover:bg-neutral-50 dark:hover:bg-white/4 transition-colors cursor-pointer"
                  >
                    {item.recordType === 'contact' ? (
                      <User className="w-4 h-4 text-[#E50914] shrink-0" />
                    ) : (
                      <FileText className="w-4 h-4 text-[#E50914] shrink-0" />
                    )}
                    <div className="flex-1 min-w-0">
                      <div className="text-sm font-medium text-neutral-900 dark:text-[#F5F5F5] truncate">
                        {item.label}
                      </div>
                      <div className="text-xs font-mono text-neutral-500 dark:text-[#A3A3A3]">
                        {idx === 0 ? 'HEAD · ' : ''}{item.recordId} · {formatDateTime(item.timestamp)}
                      </div>
                    </div>
                  </button>
                ))
              )}
            </div>
          </section>

          {/* Recently Added */}
          <section className="space-y-3">
            <h2 className="text-base font-semibold text-neutral-900 dark:text-[#F5F5F5]">
              Recently Added
            </h2>
            <div className="rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] divide-y divide-neutral-200 dark:divide-white/8">
              {added.length === 0 ? (
                <div className="p-8 text-center text-sm text-neutral-500">No records added yet.</div>
              ) : (
                added.slice(0, 12).map((item, idx) => (
                  <button
                    key={`${item.recordId}-${idx}`}
                    onClick={() => onSelectId(item.recordId)}
                    className="w-full flex items-center gap-3 p-4 text-left hover:bg-neutral-50 dark:hover:bg-white/4 transition-colors cursor-pointer"
                  >
                    {item.recordType === 'contact' ? (
                      <User className="w-4 h-4 text-neutral-400 shrink-0" />
                    ) : (
                      <FileText className="w-4 h-4 text-neutral-400 shrink-0" />
                    )}
                    <div className="flex-1 min-w-0">
                      <div className="text-sm font-medium text-neutral-900 dark:text-[#F5F5F5] truncate">
                        {item.label}
                      </div>
                      <div className="text-xs font-mono text-neutral-500 dark:text-[#A3A3A3]">
                        {item.recordId} · {formatDateTime(item.timestamp)}
                      </div>
                    </div>
                  </button>
                ))
              )}
            </div>
          </section>

          {/* Frequently Accessed (Max-Heap) */}
          <section className="space-y-3">
            <h2 className="text-base font-semibold text-neutral-900 dark:text-[#F5F5F5]">
              Frequently Accessed (Max-Heap)
            </h2>
            <div className="rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] p-4 space-y-3">
              {frequent.length === 0 ? (
                <div className="py-6 text-center text-sm text-neutral-500">No access counts yet.</div>
              ) : (
                frequent.map((f, idx) => (
                  <button
                    key={f.recordId}
                    onClick={() => onSelectId(f.recordId)}
                    className="w-full text-left group cursor-pointer"
                  >
                    <div className="flex items-center justify-between text-xs mb-1">
                      <span className="font-medium text-neutral-900 dark:text-[#F5F5F5] group-hover:text-[#E50914] truncate pr-2">
                        {idx + 1}. {f.label}
                      </span>
                      <span className="font-mono tabular-nums text-[#E50914] shrink-0">{f.accessCount}×</span>
                    </div>
                    <div className="h-1.5 rounded-full bg-neutral-200 dark:bg-white/10 overflow-hidden">
                      <div
                        className="h-full bg-[#E50914] rounded-full"
                        style={{ width: `${Math.max(8, (f.accessCount / maxFreq) * 100)}%` }}
                      />
                    </div>
                  </button>
                ))
              )}
            </div>
          </section>
        </div>
      )}
    </div>
  );
}
