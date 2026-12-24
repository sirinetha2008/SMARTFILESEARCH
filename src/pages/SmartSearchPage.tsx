import { useEffect, useState } from 'react';
import { Search, User, FileText, Gauge, ArrowRight } from 'lucide-react';
import { api, formatBytes } from '../services/api';
import type { AnyRecord, BenchmarkPayload, SearchPayload } from '../services/types';

interface Props {
  initialQuery?: string;
  onSelectId: (id: string) => void;
}

function highlightMatch(text: string, needle: string) {
  const q = needle.trim();
  if (!q) return text;
  const idx = text.toLowerCase().indexOf(q.toLowerCase());
  if (idx === -1) return text;
  return (
    <>
      {text.slice(0, idx)}
      <mark className="bg-[#E50914]/25 text-inherit rounded px-0.5">{text.slice(idx, idx + q.length)}</mark>
      {text.slice(idx + q.length)}
    </>
  );
}

export function SmartSearchPage({ initialQuery = '', onSelectId }: Props) {
  const [query, setQuery] = useState(initialQuery);
  const [mode, setMode] = useState<'smart' | 'prefix'>('smart');
  const [typeFilter, setTypeFilter] = useState<'all' | 'contact' | 'document'>('all');
  const [payload, setPayload] = useState<SearchPayload | null>(null);
  const [loading, setLoading] = useState(false);
  const [benchmark, setBenchmark] = useState<BenchmarkPayload | null>(null);
  const [benchBusy, setBenchBusy] = useState(false);

  useEffect(() => {
    if (initialQuery) setQuery(initialQuery);
  }, [initialQuery]);

  useEffect(() => {
    const trimmed = query.trim();
    if (!trimmed) {
      setPayload(null);
      return;
    }

    let active = true;
    const timer = setTimeout(async () => {
      setLoading(true);
      try {
        const res =
          mode === 'prefix'
            ? await api.prefixSearch(trimmed, typeFilter)
            : await api.smartSearch(trimmed, typeFilter);
        if (active) setPayload(res.data);
      } catch {
        if (active) setPayload(null);
      } finally {
        if (active) setLoading(false);
      }
    }, 120);

    return () => {
      active = false;
      clearTimeout(timer);
    };
  }, [query, mode, typeFilter]);

  const runBenchmark = async () => {
    setBenchBusy(true);
    try {
      const target = query.trim() || 'CON-1001';
      const res = await api.benchmarkSearch(target);
      setBenchmark(res.data);
    } finally {
      setBenchBusy(false);
    }
  };

  return (
    <div className="space-y-8 page-enter">
      <div>
        <h1 className="font-display text-3xl font-bold tracking-tight text-neutral-900 dark:text-[#F5F5F5]">
          Unified Smart Search
        </h1>
        <p className="text-sm text-neutral-500 dark:text-[#A3A3A3]">
          Routes ID, phone, and email to the C++ Hash Table (O(1) avg), and names/prefixes to the AVL Tree (O(log n + k))
        </p>
      </div>

      {/* Search Bar Box */}
      <div className="rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] p-5 space-y-4">
        <div className="relative">
          <Search className="absolute left-4 top-1/2 -translate-y-1/2 w-5 h-5 text-[#E50914]" />
          <input
            value={query}
            onChange={(e) => setQuery(e.target.value)}
            placeholder="Try CON-1001, Aarav, +91 98765 43210, aarav.mehta@aurora.edu, DOC-2002, or prefix 'AD'…"
            className="w-full pl-12 pr-4 py-3.5 text-base rounded-lg border border-neutral-300 dark:border-white/15 bg-neutral-50 dark:bg-[#111111] text-neutral-900 dark:text-[#F5F5F5] placeholder:text-neutral-400 focus:outline-none focus:ring-2 focus:ring-[#E50914]/50 focus:border-[#E50914]"
          />
        </div>

        <div className="flex flex-wrap items-center justify-between gap-3">
          <div className="flex flex-wrap items-center gap-2">
            <div className="flex items-center gap-1 p-1 rounded-lg bg-neutral-100 dark:bg-[#0D0D0D]">
              <button
                onClick={() => setMode('smart')}
                className={`px-3 py-1.5 text-xs font-semibold rounded-md transition-colors cursor-pointer ${
                  mode === 'smart' ? 'bg-[#E50914] text-white' : 'text-neutral-600 dark:text-[#A3A3A3]'
                }`}
              >
                Auto-Dispatch
              </button>
              <button
                onClick={() => setMode('prefix')}
                className={`px-3 py-1.5 text-xs font-semibold rounded-md transition-colors cursor-pointer ${
                  mode === 'prefix' ? 'bg-[#E50914] text-white' : 'text-neutral-600 dark:text-[#A3A3A3]'
                }`}
              >
                AVL Prefix Mode
              </button>
            </div>

            <div className="flex items-center gap-1 p-1 rounded-lg bg-neutral-100 dark:bg-[#0D0D0D]">
              {(['all', 'contact', 'document'] as const).map((tf) => (
                <button
                  key={tf}
                  onClick={() => setTypeFilter(tf)}
                  className={`px-3 py-1.5 text-xs font-medium capitalize rounded-md transition-colors cursor-pointer ${
                    typeFilter === tf
                      ? 'bg-white dark:bg-[#262626] text-neutral-900 dark:text-white'
                      : 'text-neutral-600 dark:text-[#A3A3A3]'
                  }`}
                >
                  {tf}
                </button>
              ))}
            </div>
          </div>

          <button
            onClick={runBenchmark}
            disabled={benchBusy}
            className="inline-flex items-center gap-1.5 px-3.5 py-2 text-xs font-semibold rounded-lg border border-neutral-300 dark:border-white/15 text-neutral-800 dark:text-neutral-200 hover:border-[#E50914] hover:text-[#E50914] transition-colors cursor-pointer disabled:opacity-50"
          >
            <Gauge className="w-4 h-4" />
            {benchBusy ? 'Benchmarking…' : 'Compare Indexed vs Linear'}
          </button>
        </div>
      </div>

      {/* Live Benchmark Comparison */}
      {benchmark && (
        <div className="rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] p-5">
          <div className="flex flex-wrap items-baseline justify-between gap-2 mb-4">
            <h3 className="text-sm font-semibold text-neutral-900 dark:text-[#F5F5F5]">
              Measured C++ Search Comparison · Query “{benchmark.query}”
            </h3>
            <span className="text-xs font-mono tabular-nums text-neutral-500 dark:text-[#A3A3A3]">
              Averaged over {benchmark.iterations} runs on {benchmark.totalRecords} records
            </span>
          </div>
          <div className="grid grid-cols-1 sm:grid-cols-3 gap-4">
            <div className="p-3.5 rounded-lg bg-neutral-50 dark:bg-[#111111]">
              <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">Indexed (Hash / AVL)</div>
              <div className="mt-1 text-2xl font-mono font-semibold tabular-nums text-[#22C55E]">
                {benchmark.indexedAvgUs.toFixed(2)} µs
              </div>
            </div>
            <div className="p-3.5 rounded-lg bg-neutral-50 dark:bg-[#111111]">
              <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">Linear Scan Baseline</div>
              <div className="mt-1 text-2xl font-mono font-semibold tabular-nums text-neutral-900 dark:text-[#F5F5F5]">
                {benchmark.linearAvgUs.toFixed(2)} µs
              </div>
            </div>
            <div className="p-3.5 rounded-lg bg-neutral-50 dark:bg-[#111111]">
              <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">Observed Ratio</div>
              <div className="mt-1 text-2xl font-mono font-semibold tabular-nums text-[#E50914]">
                {benchmark.speedupFactor.toFixed(2)}×
              </div>
            </div>
          </div>
        </div>
      )}

      {/* Results Area */}
      {!query.trim() ? (
        <div className="p-8 rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] text-center space-y-4">
          <div className="text-sm text-neutral-500 dark:text-[#A3A3A3]">
            Select a sample query to inspect which C++ data structure executes the lookup:
          </div>
          <div className="flex flex-wrap justify-center gap-2">
            {[
              { label: 'ID: CON-1001', val: 'CON-1001' },
              { label: 'Duplicate Name: Aarav', val: 'Aarav' },
              { label: 'Phone: 9876543210', val: '9876543210' },
              { label: 'Email: aarav.mehta@aurora.edu', val: 'aarav.mehta@aurora.edu' },
              { label: 'Doc ID: DOC-2002', val: 'DOC-2002' },
              { label: 'Prefix: AD', val: 'AD' },
            ].map((s) => (
              <button
                key={s.val}
                onClick={() => setQuery(s.val)}
                className="px-3.5 py-2 text-xs font-mono rounded-lg border border-neutral-200 dark:border-white/12 text-neutral-700 dark:text-neutral-300 hover:border-[#E50914] hover:text-[#E50914] transition-colors cursor-pointer"
              >
                {s.label}
              </button>
            ))}
          </div>
        </div>
      ) : loading ? (
        <div className="py-12 text-center text-sm text-neutral-500">Searching live C++17 indexes…</div>
      ) : payload ? (
        <div className="space-y-4">
          <div className="grid grid-cols-1 sm:grid-cols-3 gap-4 border-y border-neutral-200 dark:border-white/10 py-3.5 text-sm">
            <div>
              <span className="text-xs text-neutral-500 dark:text-[#A3A3A3] block">Data Structure Used</span>
              <span className="font-semibold text-neutral-900 dark:text-[#F5F5F5]">{payload.dataStructure}</span>
            </div>
            <div>
              <span className="text-xs text-neutral-500 dark:text-[#A3A3A3] block">Theoretical Complexity</span>
              <span className="font-mono text-xs text-neutral-800 dark:text-neutral-200">{payload.complexity}</span>
            </div>
            <div className="sm:text-right">
              <span className="text-xs text-neutral-500 dark:text-[#A3A3A3] block">Measured Execution Time</span>
              <span className="font-mono font-semibold tabular-nums text-[#E50914]">
                {payload.executionTimeUs.toFixed(2)} µs · {payload.count} match(es)
              </span>
            </div>
          </div>

          {payload.results.length === 0 ? (
            <div className="py-16 px-6 text-center rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818]">
              <h3 className="text-base font-semibold text-neutral-900 dark:text-[#F5F5F5]">
                No records found for “{query}”
              </h3>
              <p className="mt-1 text-sm text-neutral-500 dark:text-[#A3A3A3]">
                Try searching with a shorter prefix, exact ID, or switch to Auto-Dispatch mode.
              </p>
            </div>
          ) : (
            <div className="grid grid-cols-1 md:grid-cols-2 gap-4">
              {payload.results.map((rec: AnyRecord) => {
                const isContact = rec.type === 'contact';
                return (
                  <button
                    key={rec.id}
                    onClick={() => onSelectId(rec.id)}
                    className="group text-left p-5 rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] hover:border-[#E50914] transition-colors flex items-start gap-4 cursor-pointer"
                  >
                    <div className="p-2.5 rounded-lg bg-[#E50914]/12 text-[#E50914] shrink-0">
                      {isContact ? <User className="w-5 h-5" /> : <FileText className="w-5 h-5" />}
                    </div>
                    <div className="flex-1 min-w-0">
                      <div className="text-xs font-mono tabular-nums text-neutral-500 dark:text-[#A3A3A3]">
                        {highlightMatch(rec.id, query)} · {isContact ? 'Contact' : rec.fileType} · {rec.category}
                      </div>
                      <div className="mt-1 text-base font-semibold text-neutral-900 dark:text-[#F5F5F5] truncate group-hover:text-[#E50914]">
                        {highlightMatch(rec.name, query)}
                      </div>
                      <div className="mt-1 text-xs text-neutral-500 dark:text-[#A3A3A3] truncate">
                        {isContact
                          ? `${rec.phoneNumber} · ${rec.email}`
                          : `${formatBytes(rec.fileSizeKb)} · ${rec.filePath}`}
                      </div>
                    </div>
                    <ArrowRight className="w-4 h-4 text-neutral-400 group-hover:text-[#E50914] shrink-0 mt-1" />
                  </button>
                );
              })}
            </div>
          )}
        </div>
      ) : null}
    </div>
  );
}
