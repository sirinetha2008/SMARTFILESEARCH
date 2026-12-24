import { useEffect, useState } from 'react';
import { RefreshCw } from 'lucide-react';
import { api } from '../services/api';
import type {
  AvlVizPayload,
  BstVizPayload,
  HashingVizPayload,
  LinkedListVizPayload,
} from '../services/types';
import { HashTableViz } from '../visualizations/HashTableViz';
import { TreeViz } from '../visualizations/TreeViz';
import { LinkedListViz } from '../visualizations/LinkedListViz';

interface Props {
  refreshKey: number;
  onSelectId: (id: string) => void;
  onUndo: () => void;
}

type Tab = 'hashing' | 'avl' | 'bst' | 'linkedlist';

export function VisualizerPage({ refreshKey, onSelectId, onUndo }: Props) {
  const [tab, setTab] = useState<Tab>('hashing');
  const [hashing, setHashing] = useState<HashingVizPayload | null>(null);
  const [avl, setAvl] = useState<AvlVizPayload | null>(null);
  const [bst, setBst] = useState<BstVizPayload | null>(null);
  const [linkedList, setLinkedList] = useState<LinkedListVizPayload | null>(null);
  const [loading, setLoading] = useState(true);
  const [localReload, setLocalReload] = useState(0);

  useEffect(() => {
    let active = true;
    const load = async () => {
      setLoading(true);
      try {
        const [hRes, aRes, bRes, lRes] = await Promise.all([
          api.getHashingViz(),
          api.getAvlViz(),
          api.getBstViz(),
          api.getLinkedListViz(),
        ]);
        if (!active) return;
        setHashing(hRes.data);
        setAvl(aRes.data);
        setBst(bRes.data);
        setLinkedList(lRes.data);
      } finally {
        if (active) setLoading(false);
      }
    };
    load();
    return () => {
      active = false;
    };
  }, [refreshKey, localReload]);

  return (
    <div className="space-y-6 page-enter">
      {/* Banner Header */}
      <section className="relative overflow-hidden rounded-2xl bg-[#141414] border border-neutral-200 dark:border-white/10 px-6 sm:px-8 py-8">
        <img
          src="/src/assets/images/smartindex_dsa_banner_1798085789719.jpg"
          alt="Connected data structure nodes"
          referrerPolicy="no-referrer"
          className="absolute inset-0 w-full h-full object-cover object-center opacity-50"
        />
        <div className="absolute inset-0 bg-gradient-to-r from-[#0B0B0B]/95 via-[#0B0B0B]/75 to-transparent" />
        <div className="relative z-10 flex flex-wrap items-end justify-between gap-4">
          <div>
            <h1 className="font-display text-3xl sm:text-4xl font-bold tracking-tight text-white">
              Live DSA Visualizer
            </h1>
            <p className="mt-1 text-sm text-neutral-300 max-w-xl">
              Directly renders live memory structures exported from the compiled C++17 backend. Every add, edit, view, or delete updates these views immediately.
            </p>
          </div>
          <button
            onClick={() => setLocalReload((x) => x + 1)}
            className="inline-flex items-center gap-2 px-4 py-2 text-xs font-semibold rounded-lg bg-white/12 hover:bg-white/20 text-white backdrop-blur-xs transition-colors cursor-pointer"
          >
            <RefreshCw className={`w-3.5 h-3.5 ${loading ? 'animate-spin' : ''}`} />
            Refresh State
          </button>
        </div>
      </section>

      {/* Tabs */}
      <div className="flex flex-wrap items-center gap-1 p-1 rounded-lg bg-neutral-100 dark:bg-[#0D0D0D] w-fit">
        {[
          { id: 'hashing', label: 'Hash Tables (M1)' },
          { id: 'avl', label: 'AVL Tree (M2)' },
          { id: 'bst', label: 'BST & Traversals (M3)' },
          { id: 'linkedlist', label: 'Linked List & Heap (M4)' },
        ].map((t) => (
          <button
            key={t.id}
            onClick={() => setTab(t.id as Tab)}
            className={`px-4 py-2 text-xs font-semibold rounded-md transition-colors whitespace-nowrap shrink-0 cursor-pointer ${
              tab === t.id
                ? 'bg-[#E50914] text-white'
                : 'text-neutral-600 dark:text-[#A3A3A3] hover:text-neutral-900 dark:hover:text-white'
            }`}
          >
            {t.label}
          </button>
        ))}
      </div>

      {/* Active Visualizer Body */}
      <div className="rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] p-5 sm:p-6">
        {loading && !hashing ? (
          <div className="py-16 text-center text-sm text-neutral-500">Reading live structures from C++ backend…</div>
        ) : tab === 'hashing' && hashing ? (
          <HashTableViz data={hashing} onSelectId={onSelectId} />
        ) : tab === 'avl' && avl ? (
          <TreeViz mode="avl" avlData={avl} onSelectId={onSelectId} />
        ) : tab === 'bst' && bst ? (
          <TreeViz mode="bst" bstData={bst} onSelectId={onSelectId} />
        ) : tab === 'linkedlist' && linkedList ? (
          <LinkedListViz data={linkedList} onSelectId={onSelectId} onUndo={onUndo} />
        ) : null}
      </div>
    </div>
  );
}
