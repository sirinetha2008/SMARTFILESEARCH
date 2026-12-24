import { useState } from 'react';
import { Play, Download, CheckCircle2, XCircle, FileCode2 } from 'lucide-react';
import { api } from '../services/api';
import type { CppTestResult } from '../services/types';

const MEMBERS = [
  {
    name: 'Member 1',
    module: 'Hashing and Exact Search',
    algorithms: 'FNV-1a hashing, prime-sized bucket array, separate chaining, dynamic rehashing, duplicate phone/email detection.',
    files: ['HashTable.h', 'HashTable.cpp', 'ExactSearch.h', 'ExactSearch.cpp', 'test_hashing.cpp', 'README.md'],
    complexity: 'O(1) avg · O(n) worst-case',
    description: 'Builds three independent custom hash tables for ID, normalized phone, and normalized email lookups without std::unordered_map.',
  },
  {
    name: 'Member 2',
    module: 'AVL Tree and Smart Search',
    algorithms: 'Height & balance factor tracking, LL / RR / LR / RL rotations, case-insensitive normalization, pruned prefix range search.',
    files: ['AVLTree.h', 'AVLTree.cpp', 'SmartSearch.h', 'SmartSearch.cpp', 'test_avl.cpp', 'README.md'],
    complexity: 'O(log n) insert/delete · O(log n + k) search',
    description: 'Maintains a strictly balanced AVL tree supporting multiple records with identical names inside per-node ID lists.',
  },
  {
    name: 'Member 3',
    module: 'BST and Ordered Record Management',
    algorithms: 'Custom BST insert/delete (0/1/2 children), inorder, preorder, postorder traversals, ascending/descending sorting, BST validation.',
    files: ['BST.h', 'BST.cpp', 'RecordOrdering.h', 'RecordOrdering.cpp', 'test_bst.cpp', 'README.md'],
    complexity: 'O(n) traversal · O(n) worst-case search',
    description: 'Provides alphabetical record listing, traversal sequences, and strict min/max key invariant verification.',
  },
  {
    name: 'Member 4',
    module: 'Linked List, History and Storage',
    algorithms: 'Doubly linked list LRU history, binary Max-Heap top-K ranking, atomic JSON file storage, index rebuild on restart.',
    files: ['LinkedList.h', 'LinkedList.cpp', 'HistoryManager.h', 'HistoryManager.cpp', 'FileStorage.h', 'FileStorage.cpp', 'test_history.cpp', 'README.md'],
    complexity: 'O(1) head insert · O(k log n) Max-Heap',
    description: 'Tracks recently accessed/added records, access counters, and persists contacts.json, documents.json, and history.json safely to disk.',
  },
  {
    name: 'Member 5',
    module: 'Backend Integration and User Interface',
    algorithms: 'REST API routing (Crow + built-in POSIX adapter), Undo Stack (LIFO), CSV import/export, linear vs indexed benchmark, React UI.',
    files: ['RecordManager.h', 'RecordManager.cpp', 'ApiRoutes.h', 'ApiRoutes.cpp', 'main.cpp', 'test_integration.cpp', 'README.md'],
    complexity: 'O(1) Undo push/pop · Thread-safe CRUD',
    description: 'Unifies all four DSA modules behind validated REST endpoints, consistency guarantees, documentation, and the Netflix-inspired interface.',
  },
];

export function TeamPage() {
  const [running, setRunning] = useState(false);
  const [results, setResults] = useState<CppTestResult[] | null>(null);
  const [allPassed, setAllPassed] = useState<boolean | null>(null);
  const [error, setError] = useState<string | null>(null);

  const runTests = async () => {
    setRunning(true);
    setError(null);
    try {
      const res = await api.runCppTests();
      setResults(res.data.results);
      setAllPassed(res.data.allPassed);
    } catch (err) {
      setError(err instanceof Error ? err.message : 'Unable to execute C++ unit tests.');
    } finally {
      setRunning(false);
    }
  };

  return (
    <div className="space-y-8 page-enter">
      <div className="flex flex-wrap items-end justify-between gap-4">
        <div>
          <h1 className="font-display text-3xl font-bold tracking-tight text-neutral-900 dark:text-[#F5F5F5]">
            Team Contributions & C++ Verification
          </h1>
          <p className="text-sm text-neutral-500 dark:text-[#A3A3A3]">
            Group 10 · Aurora University · Five cleanly separated C++17 modules
          </p>
        </div>
        <div className="flex flex-wrap items-center gap-2.5">
          <button
            onClick={runTests}
            disabled={running}
            className="inline-flex items-center gap-2 px-4 py-2 text-xs font-semibold rounded-lg bg-[#E50914] hover:bg-[#F40612] text-white transition-colors cursor-pointer disabled:opacity-50"
          >
            <Play className="w-3.5 h-3.5" />
            {running ? 'Running Binaries…' : 'Run All C++ Unit Tests'}
          </button>
          <a
            href="/api/project/export"
            download="SmartIndex-Group10-CPP17.tar.gz"
            className="inline-flex items-center gap-2 px-4 py-2 text-xs font-semibold rounded-lg border border-neutral-300 dark:border-white/15 text-neutral-800 dark:text-neutral-100 hover:bg-neutral-100 dark:hover:bg-white/6 transition-colors"
          >
            <Download className="w-3.5 h-3.5" />
            Download Source Archive
          </a>
        </div>
      </div>

      {/* Live Test Runner Output */}
      {(error || results) && (
        <section className="rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] p-5 space-y-4">
          <div className="flex items-center justify-between">
            <h2 className="text-sm font-semibold text-neutral-900 dark:text-[#F5F5F5]">
              Compiled C++17 Test Suite Output
            </h2>
            {allPassed !== null && (
              <span className={`text-xs font-semibold ${allPassed ? 'text-[#22C55E]' : 'text-[#EF4444]'}`}>
                {allPassed ? '5 / 5 suites passed' : 'One or more suites failed'}
              </span>
            )}
          </div>
          {error ? (
            <div className="text-sm text-[#EF4444]">{error}</div>
          ) : (
            <div className="divide-y divide-neutral-200 dark:divide-white/8">
              {results?.map((r) => (
                <div key={r.file} className="py-3 flex flex-col sm:flex-row sm:items-center justify-between gap-2">
                  <div className="flex items-start gap-2.5">
                    {r.passed ? (
                      <CheckCircle2 className="w-4 h-4 text-[#22C55E] mt-0.5 shrink-0" />
                    ) : (
                      <XCircle className="w-4 h-4 text-[#EF4444] mt-0.5 shrink-0" />
                    )}
                    <div>
                      <div className="text-sm font-medium text-neutral-900 dark:text-[#F5F5F5]">
                        {r.member} — {r.module}
                      </div>
                      <pre className="mt-1 text-xs font-mono text-neutral-500 dark:text-[#A3A3A3] whitespace-pre-wrap">
                        {r.output}
                      </pre>
                    </div>
                  </div>
                  <span className="font-mono text-xs tabular-nums text-neutral-500 dark:text-[#A3A3A3] shrink-0">
                    {r.durationMs.toFixed(2)} ms
                  </span>
                </div>
              ))}
            </div>
          )}
        </section>
      )}

      {/* 5 Member Contribution Cards */}
      <div className="grid grid-cols-1 md:grid-cols-2 xl:grid-cols-3 gap-5">
        {MEMBERS.map((m) => (
          <article
            key={m.name}
            className="rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] p-6 flex flex-col justify-between gap-5"
          >
            <div>
              <div className="text-xs font-semibold text-[#E50914]">{m.name}</div>
              <h3 className="mt-1 text-lg font-semibold text-neutral-900 dark:text-[#F5F5F5]">{m.module}</h3>
              <p className="mt-2.5 text-sm text-neutral-600 dark:text-[#A3A3A3] leading-relaxed">
                {m.description}
              </p>
              <div className="mt-4 pt-4 border-t border-neutral-200 dark:border-white/8 space-y-2 text-xs">
                <div>
                  <span className="text-neutral-500 dark:text-[#A3A3A3]">Algorithms: </span>
                  <span className="text-neutral-800 dark:text-neutral-200">{m.algorithms}</span>
                </div>
                <div>
                  <span className="text-neutral-500 dark:text-[#A3A3A3]">Complexity: </span>
                  <span className="font-mono text-neutral-900 dark:text-[#F5F5F5]">{m.complexity}</span>
                </div>
              </div>
            </div>

            <div className="flex flex-wrap gap-1.5 text-[11px] font-mono text-neutral-500 dark:text-[#A3A3A3]">
              <FileCode2 className="w-3.5 h-3.5 text-[#E50914] shrink-0 mr-0.5 mt-0.5" />
              {m.files.join(' · ')}
            </div>
          </article>
        ))}
      </div>
    </div>
  );
}
