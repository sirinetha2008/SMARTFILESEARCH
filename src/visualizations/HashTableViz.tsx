import { useState } from 'react';
import { ArrowRight } from 'lucide-react';
import type { HashingVizPayload } from '../services/types';

interface Props {
  data: HashingVizPayload;
  onSelectId: (id: string) => void;
}

export function HashTableViz({ data, onSelectId }: Props) {
  const [tableIdx, setTableIdx] = useState(0);
  const [onlyOccupied, setOnlyOccupied] = useState(true);

  const table = data.tables[tableIdx] || data.tables[0];
  if (!table) return null;

  const visibleBuckets = onlyOccupied
    ? table.buckets.filter((b) => b.chainLength > 0)
    : table.buckets;

  return (
    <div className="space-y-6">
      <div className="flex flex-wrap items-center justify-between gap-4">
        <div className="flex items-center gap-1 p-1 rounded-lg bg-neutral-100 dark:bg-[#0D0D0D]">
          {data.tables.map((t, i) => (
            <button
              key={t.name}
              onClick={() => setTableIdx(i)}
              className={`px-3.5 py-1.5 text-xs font-semibold rounded-md transition-colors whitespace-nowrap shrink-0 cursor-pointer ${
                tableIdx === i
                  ? 'bg-[#E50914] text-white'
                  : 'text-neutral-600 dark:text-[#A3A3A3] hover:text-neutral-900 dark:hover:text-white'
              }`}
            >
              {t.name} ({t.entryCount})
            </button>
          ))}
        </div>

        <label className="inline-flex items-center gap-2 text-xs text-neutral-600 dark:text-[#A3A3A3] cursor-pointer select-none">
          <input
            type="checkbox"
            checked={onlyOccupied}
            onChange={(e) => setOnlyOccupied(e.target.checked)}
            className="accent-[#E50914]"
          />
          Show occupied buckets only
        </label>
      </div>

      {/* Metrics row */}
      <div className="grid grid-cols-2 sm:grid-cols-4 gap-4 border-y border-neutral-200 dark:border-white/10 py-4">
        <div>
          <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">Buckets</div>
          <div className="mt-1 text-xl font-semibold font-mono tabular-nums text-neutral-900 dark:text-[#F5F5F5]">
            {table.usedBuckets} / {table.bucketCount}
          </div>
        </div>
        <div>
          <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">Load Factor</div>
          <div className="mt-1 text-xl font-semibold font-mono tabular-nums text-neutral-900 dark:text-[#F5F5F5]">
            {table.loadFactor.toFixed(2)}
          </div>
        </div>
        <div>
          <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">Collisions</div>
          <div className={`mt-1 text-xl font-semibold font-mono tabular-nums ${table.collisionCount > 0 ? 'text-[#E50914]' : 'text-[#22C55E]'}`}>
            {table.collisionCount}
          </div>
        </div>
        <div>
          <div className="text-xs text-neutral-500 dark:text-[#A3A3A3]">Max Chain</div>
          <div className="mt-1 text-xl font-semibold font-mono tabular-nums text-neutral-900 dark:text-[#F5F5F5]">
            {table.maxChainLength}
          </div>
        </div>
      </div>

      {/* Buckets & Separate Chaining */}
      <div className="space-y-2.5 max-h-[520px] overflow-y-auto pr-1">
        {visibleBuckets.length === 0 ? (
          <div className="py-12 text-center text-sm text-neutral-500 dark:text-[#A3A3A3]">
            This hash table is currently empty.
          </div>
        ) : (
          visibleBuckets.map((bucket) => (
            <div
              key={bucket.index}
              className={`flex flex-col sm:flex-row sm:items-center gap-3 p-3 rounded-lg border transition-colors ${
                bucket.hasCollision
                  ? 'border-[#E50914]/45 bg-[#E50914]/5'
                  : 'border-neutral-200 dark:border-white/8 bg-white dark:bg-[#181818]'
              }`}
            >
              <div className="w-24 shrink-0 flex items-center justify-between sm:justify-start gap-2">
                <span className="font-mono text-xs font-semibold tabular-nums text-neutral-900 dark:text-[#F5F5F5]">
                  Bucket [{String(bucket.index).padStart(2, '0')}]
                </span>
                {bucket.hasCollision && (
                  <span className="text-[11px] font-medium text-[#E50914]">Collision</span>
                )}
              </div>

              {bucket.chain.length === 0 ? (
                <span className="text-xs font-mono text-neutral-400">NULL</span>
              ) : (
                <div className="flex flex-wrap items-center gap-2 min-w-0">
                  {bucket.chain.map((node, idx) => (
                    <div key={`${node.key}-${idx}`} className="flex items-center gap-2">
                      <button
                        onClick={() => onSelectId(node.value)}
                        className="group text-left px-3 py-1.5 rounded-md border border-neutral-200 dark:border-white/12 bg-neutral-50 dark:bg-[#111111] hover:border-[#E50914] transition-colors cursor-pointer"
                      >
                        <div className="text-xs font-mono text-neutral-900 dark:text-[#F5F5F5] truncate max-w-[190px] group-hover:text-[#E50914]">
                          {node.key}
                        </div>
                        <div className="text-[11px] font-mono tabular-nums text-neutral-500 dark:text-[#A3A3A3]">
                          → {node.value}
                        </div>
                      </button>
                      {idx < bucket.chain.length - 1 ? (
                        <ArrowRight className="w-3.5 h-3.5 text-[#E50914] shrink-0" />
                      ) : (
                        <span className="text-[11px] font-mono text-neutral-400">→ NULL</span>
                      )}
                    </div>
                  ))}
                </div>
              )}
            </div>
          ))
        )}
      </div>
    </div>
  );
}
