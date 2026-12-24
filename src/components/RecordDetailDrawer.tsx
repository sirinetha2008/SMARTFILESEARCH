import { X, Pencil, Trash2, User, FileText } from 'lucide-react';
import type { AnyRecord, ContactRecord, DocumentRecord } from '../services/types';
import { formatBytes, formatDateTime } from '../services/api';

interface Props {
  record: AnyRecord | null;
  onClose: () => void;
  onEdit: (record: AnyRecord) => void;
  onDelete: (record: AnyRecord) => void;
}

export function RecordDetailDrawer({ record, onClose, onEdit, onDelete }: Props) {
  if (!record) return null;

  const isContact = record.type === 'contact';
  const c = record as ContactRecord;
  const d = record as DocumentRecord;

  const Row = ({ label, value, mono = false }: { label: string; value: string | number; mono?: boolean }) => (
    <div className="py-3 border-b border-neutral-200 dark:border-white/8 flex items-baseline justify-between gap-4">
      <span className="text-xs text-neutral-500 dark:text-[#A3A3A3] shrink-0">{label}</span>
      <span
        className={`text-sm text-neutral-900 dark:text-[#F5F5F5] text-right break-all ${
          mono ? 'font-mono tabular-nums text-xs' : ''
        }`}
      >
        {value || '—'}
      </span>
    </div>
  );

  return (
    <div className="fixed inset-0 z-[85] flex justify-end bg-black/65 backdrop-blur-xs" onClick={onClose}>
      <div
        className="w-full max-w-md h-full bg-white dark:bg-[#141414] border-l border-neutral-200 dark:border-white/10 shadow-2xl flex flex-col"
        onClick={(e) => e.stopPropagation()}
      >
        <div className="flex items-start justify-between p-6 border-b border-neutral-200 dark:border-white/10">
          <div className="flex items-start gap-3 min-w-0">
            <div className="p-2.5 rounded-lg bg-[#E50914]/12 text-[#E50914] shrink-0">
              {isContact ? <User className="w-5 h-5" /> : <FileText className="w-5 h-5" />}
            </div>
            <div className="min-w-0">
              <div className="text-xs text-neutral-500 dark:text-[#A3A3A3] font-mono tabular-nums">
                {record.id} · {isContact ? 'Contact' : 'Document'}
              </div>
              <h2 className="mt-1 text-xl font-semibold text-neutral-900 dark:text-[#F5F5F5] truncate">
                {isContact ? c.fullName : d.documentName}
              </h2>
            </div>
          </div>
          <button
            onClick={onClose}
            aria-label="Close details"
            className="p-1 text-neutral-400 hover:text-neutral-900 dark:hover:text-white cursor-pointer"
          >
            <X className="w-5 h-5" />
          </button>
        </div>

        <div className="flex-1 overflow-y-auto px-6 py-4">
          {isContact ? (
            <>
              <Row label="Full Name" value={c.fullName} />
              <Row label="Phone Number" value={c.phoneNumber} mono />
              <Row label="Email Address" value={c.email} />
              <Row label="Organization" value={c.organization} />
              <Row label="Category" value={c.category} />
              <Row label="Address" value={c.address} />
            </>
          ) : (
            <>
              <Row label="Document Name" value={d.documentName} />
              <Row label="File Type" value={d.fileType} mono />
              <Row label="File Size" value={formatBytes(d.fileSizeKb)} mono />
              <Row label="File Path" value={d.filePath} mono />
              <Row label="Category" value={d.category} />
              <Row label="Tags" value={(d.tags || []).join(' · ') || '—'} />
            </>
          )}
          <Row label="Access Count" value={`${record.accessCount}×`} mono />
          <Row label="Created" value={formatDateTime(record.createdAt)} mono />
          <Row label="Last Updated" value={formatDateTime(record.updatedAt)} mono />
          <p className="mt-5 text-xs text-neutral-500 dark:text-[#A3A3A3] leading-relaxed">
            Viewing this record fetched it through the C++ Hash Table O(1) lookup, moved it to the head of the Doubly Linked List history, and updated its Max-Heap access count.
          </p>
        </div>

        <div className="p-5 border-t border-neutral-200 dark:border-white/10 flex items-center gap-3">
          <button
            onClick={() => onEdit(record)}
            className="flex-1 inline-flex items-center justify-center gap-2 px-4 py-2.5 text-sm font-semibold rounded-lg bg-neutral-900 dark:bg-white text-white dark:text-neutral-900 hover:opacity-90 transition-opacity cursor-pointer"
          >
            <Pencil className="w-4 h-4" />
            Edit
          </button>
          <button
            onClick={() => onDelete(record)}
            className="inline-flex items-center justify-center gap-2 px-4 py-2.5 text-sm font-semibold rounded-lg bg-[#E50914] hover:bg-[#F40612] text-white transition-colors cursor-pointer"
          >
            <Trash2 className="w-4 h-4" />
            Delete
          </button>
        </div>
      </div>
    </div>
  );
}
