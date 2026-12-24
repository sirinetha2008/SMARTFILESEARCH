import { useEffect, useRef, useState } from 'react';
import { Search, User, FileText, X, ArrowRight } from 'lucide-react';
import { api } from '../services/api';
import type { AnyRecord, SearchPayload } from '../services/types';

interface Props {
  open: boolean;
  onClose: () => void;
  onSelectRecord: (record: AnyRecord) => void;
  onOpenSearchPage: (query: string) => void;
}

export function CommandPalette({ open, onClose, onSelectRecord, onOpenSearchPage }: Props) {
  const [query, setQuery] = useState('');
  const [payload, setPayload] = useState<SearchPayload | null>(null);
  const [loading, setLoading] = useState(false);
  const inputRef = useRef<HTMLInputElement>(null);

  useEffect(() => {
    if (open) {
      setTimeout(() => inputRef.current?.focus(), 30);
    } else {
      setQuery('');
      setPayload(null);
    }
  }, [open]);

  useEffect(() => {
    if (!open) return;
    const trimmed = query.trim();
    if (!trimmed) {
      setPayload(null);
      return;
    }

    const timer = setTimeout(async () => {
      setLoading(true);
      try {
        const res = await api.smartSearch(trimmed);
        setPayload(res.data);
      } catch {
        setPayload(null);
      } finally {
        setLoading(false);
      }
    }, 140);

    return () => clearTimeout(timer);
  }, [query, open]);

  if (!open) return null;

  return (
    <div
      className="fixed inset-0 z-[95] flex items-start justify-center pt-[12vh] px-4 bg-black/75 backdrop-blur-xs"
      onClick={onClose}
    >
      <div
        className="w-full max-w-2xl rounded-xl border border-neutral-200 dark:border-white/15 bg-white dark:bg-[#181818] shadow-2xl overflow-hidden"
        onClick={(e) => e.stopPropagation()}
      >
        <div className="flex items-center gap-3 px-4 py-3.5 border-b border-neutral-200 dark:border-white/10">
          <Search className="w-5 h-5 text-[#E50914] shrink-0" />
          <input
            ref={inputRef}
            value={query}
            onChange={(e) => setQuery(e.target.value)}
            onKeyDown={(e) => {
              if (e.key === 'Enter' && query.trim()) {
                onOpenSearchPage(query.trim());
                onClose();
              } else if (e.key === 'Escape') {
                onClose();
              }
            }}
            placeholder="Search by ID (CON-1001), name, phone, email, or prefix…"
            className="flex-1 bg-transparent text-sm sm:text-base text-neutral-900 dark:text-[#F5F5F5] placeholder:text-neutral-400 dark:placeholder:text-neutral-500 focus:outline-none"
          />
          <button
            onClick={onClose}
            className="p-1 text-neutral-400 hover:text-neutral-900 dark:hover:text-white cursor-pointer"
          >
            <X className="w-4 h-4" />
          </button>
        </div>

        <div className="max-h-[55vh] overflow-y-auto">
          {!query.trim() ? (
            <div className="p-6 text-sm text-neutral-500 dark:text-[#A3A3A3] space-y-2">
              <p>Try searching live against the C++17 indexes:</p>
              <div className="flex flex-wrap gap-2 pt-1">
                {['CON-1001', 'Aarav', 'DOC-2002', '98765', 'aarav.mehta@aurora.edu', 'AV'].map((sample) => (
                  <button
                    key={sample}
                    onClick={() => setQuery(sample)}
                    className="px-3 py-1.5 text-xs font-mono rounded-md border border-neutral-200 dark:border-white/12 hover:border-[#E50914] hover:text-[#E50914] text-neutral-700 dark:text-neutral-300 transition-colors cursor-pointer"
                  >
                    {sample}
                  </button>
                ))}
              </div>
            </div>
          ) : loading ? (
            <div className="p-6 text-sm text-neutral-500 dark:text-[#A3A3A3]">Querying C++17 indexes…</div>
          ) : payload && payload.results.length > 0 ? (
            <div>
              <div className="px-4 py-2 text-xs text-neutral-500 dark:text-[#A3A3A3] bg-neutral-50 dark:bg-[#121212] border-b border-neutral-200 dark:border-white/8 flex items-center justify-between gap-2">
                <span className="truncate">
                  {payload.dataStructure} · {payload.complexity}
                </span>
                <span className="font-mono tabular-nums shrink-0 text-[#E50914]">
                  {payload.executionTimeUs.toFixed(1)} µs
                </span>
              </div>
              {payload.results.map((rec) => {
                const isContact = rec.type === 'contact';
                return (
                  <button
                    key={rec.id}
                    onClick={() => {
                      onSelectRecord(rec);
                      onClose();
                    }}
                    className="w-full flex items-center gap-3.5 px-4 py-3 text-left hover:bg-neutral-100 dark:hover:bg-white/6 border-b border-neutral-100 dark:border-white/6 transition-colors cursor-pointer"
                  >
                    <div className="p-2 rounded-lg bg-neutral-100 dark:bg-white/6 text-[#E50914] shrink-0">
                      {isContact ? <User className="w-4 h-4" /> : <FileText className="w-4 h-4" />}
                    </div>
                    <div className="flex-1 min-w-0">
                      <div className="text-sm font-medium text-neutral-900 dark:text-[#F5F5F5] truncate">
                        {rec.name}
                      </div>
                      <div className="text-xs text-neutral-500 dark:text-[#A3A3A3] truncate font-mono tabular-nums">
                        {rec.id} · {isContact ? rec.email : `${rec.fileType} · ${rec.category}`}
                      </div>
                    </div>
                    <ArrowRight className="w-4 h-4 text-neutral-400 shrink-0" />
                  </button>
                );
              })}
              <button
                onClick={() => {
                  onOpenSearchPage(query.trim());
                  onClose();
                }}
                className="w-full py-2.5 text-xs font-semibold text-[#E50914] hover:bg-[#E50914]/5 transition-colors cursor-pointer"
              >
                Open full results in Smart Search
              </button>
            </div>
          ) : (
            <div className="p-8 text-center">
              <div className="text-sm font-medium text-neutral-900 dark:text-[#F5F5F5]">
                No matches found for “{query}”
              </div>
              <p className="mt-1 text-xs text-neutral-500 dark:text-[#A3A3A3]">
                Searched Hash Table and AVL Tree indexes ({payload?.executionTimeUs.toFixed(1) ?? '0.0'} µs).
              </p>
            </div>
          )}
        </div>
      </div>
    </div>
  );
}
