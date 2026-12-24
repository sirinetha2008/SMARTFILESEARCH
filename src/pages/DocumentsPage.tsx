import { useEffect, useState } from 'react';
import { Search, Plus, Pencil, Trash2, Download, Eye, FileText } from 'lucide-react';
import { api, downloadTextFile, formatBytes } from '../services/api';
import type { DocumentRecord } from '../services/types';

interface Props {
  refreshKey: number;
  onAdd: () => void;
  onEdit: (doc: DocumentRecord) => void;
  onDelete: (doc: DocumentRecord) => void;
  onView: (id: string) => void;
  onToast: (kind: 'success' | 'error' | 'info', text: string) => void;
}

const LETTERS = 'ABCDEFGHIJKLMNOPQRSTUVWXYZ'.split('');

export function DocumentsPage({ refreshKey, onAdd, onEdit, onDelete, onView, onToast }: Props) {
  const [docs, setDocs] = useState<DocumentRecord[]>([]);
  const [loading, setLoading] = useState(true);
  const [query, setQuery] = useState('');
  const [prefix, setPrefix] = useState('');
  const [sort, setSort] = useState<'asc' | 'desc' | 'size' | 'frequent' | 'recent'>('asc');

  useEffect(() => {
    let active = true;
    const load = async () => {
      setLoading(true);
      try {
        const res = await api.listDocuments({ q: query.trim(), prefix, sort });
        if (active) setDocs(res.data);
      } catch (err) {
        if (active) onToast('error', err instanceof Error ? err.message : 'Failed to load documents.');
      } finally {
        if (active) setLoading(false);
      }
    };
    const timer = setTimeout(load, 120);
    return () => {
      active = false;
      clearTimeout(timer);
    };
  }, [query, prefix, sort, refreshKey]);

  const handleExport = async () => {
    try {
      const res = await api.exportCsv('documents');
      downloadTextFile(res.data.filename, res.data.csv);
      onToast('success', 'Exported documents metadata CSV from C++ backend.');
    } catch (err) {
      onToast('error', err instanceof Error ? err.message : 'Export failed.');
    }
  };

  return (
    <div className="space-y-6 page-enter">
      <div className="flex flex-wrap items-center justify-between gap-4">
        <div>
          <h1 className="font-display text-3xl font-bold tracking-tight text-neutral-900 dark:text-[#F5F5F5]">
            Document Metadata
          </h1>
          <p className="text-sm text-neutral-500 dark:text-[#A3A3A3]">
            Manage paths, categories, tags, and sizes without requiring binary file uploads
          </p>
        </div>

        <div className="flex items-center gap-2">
          <button
            onClick={handleExport}
            className="inline-flex items-center gap-1.5 px-3.5 py-2 text-xs font-medium rounded-lg border border-neutral-300 dark:border-white/12 text-neutral-700 dark:text-neutral-200 hover:bg-neutral-100 dark:hover:bg-white/6 transition-colors whitespace-nowrap shrink-0 cursor-pointer"
          >
            <Download className="w-3.5 h-3.5" />
            Export CSV
          </button>
          <button
            onClick={onAdd}
            className="inline-flex items-center gap-1.5 px-4 py-2 text-xs font-semibold rounded-lg bg-[#E50914] hover:bg-[#F40612] text-white transition-colors whitespace-nowrap shrink-0 cursor-pointer"
          >
            <Plus className="w-4 h-4" />
            Add Document
          </button>
        </div>
      </div>

      {/* Toolbar */}
      <div className="flex flex-wrap items-center gap-3">
        <div className="relative flex-1 min-w-[220px]">
          <Search className="absolute left-3.5 top-1/2 -translate-y-1/2 w-4 h-4 text-neutral-400" />
          <input
            value={query}
            onChange={(e) => setQuery(e.target.value)}
            placeholder="Search by document name, ID, type, category, or tag…"
            className="w-full pl-10 pr-4 py-2 text-sm rounded-lg border border-neutral-300 dark:border-white/12 bg-white dark:bg-[#181818] text-neutral-900 dark:text-[#F5F5F5] placeholder:text-neutral-400 focus:outline-none focus:ring-2 focus:ring-[#E50914]/40 focus:border-[#E50914]"
          />
        </div>
        <select
          value={sort}
          onChange={(e) => setSort(e.target.value as typeof sort)}
          aria-label="Sort documents"
          className="px-3 py-2 text-sm rounded-lg border border-neutral-300 dark:border-white/12 bg-white dark:bg-[#181818] text-neutral-900 dark:text-[#F5F5F5] focus:outline-none focus:border-[#E50914]"
        >
          <option value="asc">Name A → Z (BST)</option>
          <option value="desc">Name Z → A (BST)</option>
          <option value="size">Largest First</option>
          <option value="frequent">Most Accessed</option>
          <option value="recent">Recently Added</option>
        </select>
      </div>

      {/* Prefix bar */}
      <div className="flex items-center gap-1 overflow-x-auto shelf-scroll pb-1">
        <button
          onClick={() => setPrefix('')}
          className={`px-2.5 py-1 text-xs font-medium rounded-md transition-colors shrink-0 cursor-pointer ${
            prefix === ''
              ? 'bg-[#E50914] text-white'
              : 'text-neutral-600 dark:text-[#A3A3A3] hover:bg-neutral-200 dark:hover:bg-white/10'
          }`}
        >
          All
        </button>
        {LETTERS.map((ch) => (
          <button
            key={ch}
            onClick={() => setPrefix(prefix === ch ? '' : ch)}
            className={`w-7 h-7 text-xs font-mono font-medium rounded-md transition-colors shrink-0 cursor-pointer ${
              prefix === ch
                ? 'bg-[#E50914] text-white'
                : 'text-neutral-600 dark:text-[#A3A3A3] hover:bg-neutral-200 dark:hover:bg-white/10'
            }`}
          >
            {ch}
          </button>
        ))}
      </div>

      {/* Table */}
      {loading ? (
        <div className="py-12 text-center text-sm text-neutral-500 dark:text-[#A3A3A3]">
          Loading document metadata…
        </div>
      ) : docs.length === 0 ? (
        <div className="py-16 px-6 text-center rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818]">
          <FileText className="w-8 h-8 text-neutral-400 mx-auto mb-3" />
          <h3 className="text-base font-semibold text-neutral-900 dark:text-[#F5F5F5]">No matching documents</h3>
          <p className="mt-1 text-sm text-neutral-500 dark:text-[#A3A3A3]">
            {prefix || query ? 'Try adjusting your search or prefix filter.' : 'Register your first document metadata entry.'}
          </p>
          <button
            onClick={prefix || query ? () => { setPrefix(''); setQuery(''); } : onAdd}
            className="mt-4 px-4 py-2 text-xs font-semibold rounded-lg bg-[#E50914] text-white cursor-pointer"
          >
            {prefix || query ? 'Clear Filters' : 'Add Document'}
          </button>
        </div>
      ) : (
        <div className="rounded-xl border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#181818] overflow-x-auto">
          <table className="w-full text-left border-collapse min-w-[780px]">
            <thead>
              <tr className="border-b border-neutral-200 dark:border-white/10 text-xs font-medium text-neutral-500 dark:text-[#A3A3A3]">
                <th className="py-3 px-4">ID</th>
                <th className="py-3 px-4">Document Name</th>
                <th className="py-3 px-4">Type</th>
                <th className="py-3 px-4 text-right">Size</th>
                <th className="py-3 px-4">Category · Tags</th>
                <th className="py-3 px-4 text-right">Access</th>
                <th className="py-3 px-4 text-right">Actions</th>
              </tr>
            </thead>
            <tbody className="divide-y divide-neutral-200 dark:divide-white/8 text-sm">
              {docs.map((d) => (
                <tr key={d.id} className="hover:bg-neutral-50 dark:hover:bg-white/4 transition-colors">
                  <td className="py-3 px-4 font-mono text-xs tabular-nums text-neutral-500 dark:text-[#A3A3A3]">
                    {d.id}
                  </td>
                  <td className="py-3 px-4">
                    <button
                      onClick={() => onView(d.id)}
                      className="font-medium text-neutral-900 dark:text-[#F5F5F5] hover:text-[#E50914] transition-colors cursor-pointer text-left"
                    >
                      {d.documentName}
                    </button>
                    <div className="text-xs font-mono text-neutral-500 dark:text-[#A3A3A3] truncate max-w-[260px]">
                      {d.filePath}
                    </div>
                  </td>
                  <td className="py-3 px-4 font-mono text-xs text-neutral-700 dark:text-neutral-300">{d.fileType}</td>
                  <td className="py-3 px-4 font-mono text-xs tabular-nums text-right text-neutral-700 dark:text-neutral-300">
                    {formatBytes(d.fileSizeKb)}
                  </td>
                  <td className="py-3 px-4 text-xs text-neutral-600 dark:text-[#A3A3A3]">
                    {d.category}
                    {d.tags.length > 0 && ` · ${d.tags.join(', ')}`}
                  </td>
                  <td className="py-3 px-4 font-mono text-xs tabular-nums text-right text-neutral-600 dark:text-[#A3A3A3]">
                    {d.accessCount}×
                  </td>
                  <td className="py-3 px-4">
                    <div className="flex items-center justify-end gap-1">
                      <button onClick={() => onView(d.id)} title="View" className="p-1.5 rounded text-neutral-500 hover:text-neutral-900 dark:hover:text-white cursor-pointer">
                        <Eye className="w-4 h-4" />
                      </button>
                      <button onClick={() => onEdit(d)} title="Edit" className="p-1.5 rounded text-neutral-500 hover:text-neutral-900 dark:hover:text-white cursor-pointer">
                        <Pencil className="w-4 h-4" />
                      </button>
                      <button onClick={() => onDelete(d)} title="Delete" className="p-1.5 rounded text-neutral-500 hover:text-[#E50914] cursor-pointer">
                        <Trash2 className="w-4 h-4" />
                      </button>
                    </div>
                  </td>
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      )}
    </div>
  );
}
