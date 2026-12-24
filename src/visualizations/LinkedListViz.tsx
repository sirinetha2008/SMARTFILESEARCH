import { ArrowLeftRight, Undo2 } from 'lucide-react';
import type { LinkedListVizPayload } from '../services/types';
import { formatDateTime } from '../services/api';

interface Props {
  data: LinkedListVizPayload;
  onSelectId: (id: string) => void;
  onUndo: () => void;
}

export function LinkedListViz({ data, onSelectId, onUndo }: Props) {
  const accessed = data.recentlyAccessedList;
  const maxCount = Math.max(1, ...data.frequentHeapRanking.map((f) => f.accessCount));

  return (
    <div className="space-y-8">
      {/* Doubly Linked List Chain */}
      <section>
        <div className="flex flex-wrap items-baseline justify-between gap-2 mb-3">
          <h3 className="text-base font-semibold text-neutral-900 dark:text-[#F5F5F5]">
            Recently Accessed Doubly Linked List
          </h3>
          <span className="text-xs font-mono tabular-nums text-neutral-500 dark:text-[#A3A3A3]">
            Size: {accessed.size} / {accessed.maxCapacity} · HEAD: {accessed.headId ?? 'NULL'} · TAIL: {accessed.tailId ?? 'NULL'}
          </span>
        </div>

        <div className="overflow-x-auto shelf-scroll pb-3">
          {accessed.nodes.length === 0 ? (
            <div className="py-10 text-center text-sm text-neutral-500 dark:text-[#A3A3A3] rounded-lg border border-neutral-200 dark:border-white/10">
              No recently accessed records yet. Open any contact or document to insert at HEAD in O(1).
            </div>
          ) : (
            <div className="flex items-center gap-2.5 min-w-max py-2">
              <span className="text-xs font-mono text-neutral-400 px-2">NULL ←</span>
              {accessed.nodes.map((node, idx) => (
                <div key={node.recordId} className="flex items-center gap-2.5">
                  <button
                    onClick={() => onSelectId(node.recordId)}
                    className={`text-left w-52 p-3.5 rounded-lg border transition-colors cursor-pointer ${
                      idx === 0
                        ? 'border-[#E50914] bg-[#E50914]/8'
                        : 'border-neutral-200 dark:border-white/12 bg-white dark:bg-[#181818] hover:border-[#E50914]/60'
                    }`}
                  >
                    <div className="flex items-center justify-between text-[11px] font-mono text-neutral-500 dark:text-[#A3A3A3]">
                      <span>{idx === 0 ? 'HEAD' : idx === accessed.nodes.length - 1 ? 'TAIL' : `NODE ${idx}`}</span>
                      <span className="tabular-nums">{node.recordId}</span>
                    </div>
                    <div className="mt-1.5 text-sm font-semibold text-neutral-900 dark:text-[#F5F5F5] truncate">
                      {node.label}
                    </div>
                    <div className="mt-1 text-[11px] text-neutral-500 dark:text-[#A3A3A3]">
                      {node.recordType} · {formatDateTime(node.timestamp)}
                    </div>
                  </button>
                  {idx < accessed.nodes.length - 1 ? (
                    <ArrowLeftRight className="w-4 h-4 text-[#E50914] shrink-0" />
                  ) : (
                    <span className="text-xs font-mono text-neutral-400 px-2">→ NULL</span>
                  )}
                </div>
              ))}
            </div>
          )}
        </div>
      </section>

      {/* Max-Heap Ranking & Undo Stack */}
      <div className="grid grid-cols-1 lg:grid-cols-2 gap-6">
        <section>
          <div className="mb-3">
            <h3 className="text-base font-semibold text-neutral-900 dark:text-[#F5F5F5]">
              Binary Max-Heap Ranking
            </h3>
            <p className="text-xs text-neutral-500 dark:text-[#A3A3A3]">
              Extracted in O(k log n) by access frequency
            </p>
          </div>
          <div className="space-y-2.5">
            {data.frequentHeapRanking.length === 0 ? (
              <div className="text-sm text-neutral-500 py-6">No access counts recorded yet.</div>
            ) : (
              data.frequentHeapRanking.slice(0, 8).map((item, i) => (
                <button
                  key={item.recordId}
                  onClick={() => onSelectId(item.recordId)}
                  className="w-full text-left p-3 rounded-lg border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] hover:border-[#E50914]/50 transition-colors cursor-pointer"
                >
                  <div className="flex items-center justify-between gap-3 text-sm">
                    <span className="font-medium text-neutral-900 dark:text-[#F5F5F5] truncate">
                      {i + 1}. {item.label}
                    </span>
                    <span className="font-mono text-xs tabular-nums text-[#E50914] shrink-0">
                      {item.accessCount}×
                    </span>
                  </div>
                  <div className="mt-2 h-1.5 rounded-full bg-neutral-200 dark:bg-white/10 overflow-hidden">
                    <div
                      className="h-full bg-[#E50914] rounded-full transition-all duration-300"
                      style={{ width: `${Math.max(8, (item.accessCount / maxCount) * 100)}%` }}
                    />
                  </div>
                </button>
              ))
            )}
          </div>
        </section>

        <section>
          <div className="flex items-center justify-between mb-3">
            <div>
              <h3 className="text-base font-semibold text-neutral-900 dark:text-[#F5F5F5]">
                Undo Deletion Stack (LIFO)
              </h3>
              <p className="text-xs text-neutral-500 dark:text-[#A3A3A3]">
                Custom singly-linked stack for O(1) push/pop restore
              </p>
            </div>
            {data.undoStack.length > 0 && (
              <button
                onClick={onUndo}
                className="inline-flex items-center gap-1.5 px-3 py-1.5 text-xs font-semibold rounded-md bg-[#E50914] hover:bg-[#F40612] text-white transition-colors cursor-pointer"
              >
                <Undo2 className="w-3.5 h-3.5" />
                Pop & Restore
              </button>
            )}
          </div>
          {data.undoStack.length === 0 ? (
            <div className="p-6 rounded-lg border border-neutral-200 dark:border-white/10 text-sm text-neutral-500 dark:text-[#A3A3A3]">
              Stack is empty. Deleting a contact or document pushes its snapshot here for instant recovery.
            </div>
          ) : (
            <div className="space-y-2">
              {data.undoStack.map((item, idx) => (
                <div
                  key={`${item.id}-${idx}`}
                  className={`flex items-center justify-between p-3 rounded-lg border ${
                    idx === 0
                      ? 'border-[#E50914]/60 bg-[#E50914]/8'
                      : 'border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818]'
                  }`}
                >
                  <div>
                    <div className="text-sm font-medium text-neutral-900 dark:text-[#F5F5F5]">
                      {item.label}
                    </div>
                    <div className="text-xs font-mono text-neutral-500 dark:text-[#A3A3A3]">
                      {idx === 0 ? 'TOP · ' : ''}{item.id} · {item.type}
                    </div>
                  </div>
                  <span className="text-xs text-neutral-500 font-mono">
                    {formatDateTime(item.deletedAt)}
                  </span>
                </div>
              ))}
            </div>
          )}
        </section>
      </div>
    </div>
  );
}
