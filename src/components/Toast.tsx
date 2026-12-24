import { CheckCircle2, AlertTriangle, Info, X, Undo2 } from 'lucide-react';

export interface ToastMessage {
  id: number;
  kind: 'success' | 'error' | 'info';
  text: string;
  undoAction?: () => void;
}

interface Props {
  toasts: ToastMessage[];
  onDismiss: (id: number) => void;
}

export function ToastContainer({ toasts, onDismiss }: Props) {
  if (toasts.length === 0) return null;

  return (
    <div className="fixed bottom-5 right-5 z-[100] flex flex-col gap-2.5 max-w-sm w-full pointer-events-none px-4 sm:px-0">
      {toasts.map((t) => {
        const icon =
          t.kind === 'success' ? (
            <CheckCircle2 className="w-4 h-4 text-[#22C55E] shrink-0" />
          ) : t.kind === 'error' ? (
            <AlertTriangle className="w-4 h-4 text-[#EF4444] shrink-0" />
          ) : (
            <Info className="w-4 h-4 text-[#E50914] shrink-0" />
          );

        return (
          <div
            key={t.id}
            className="pointer-events-auto flex items-start gap-3 px-4 py-3 rounded-lg border border-neutral-200 dark:border-white/10 bg-white dark:bg-[#1E1E1E] text-neutral-900 dark:text-[#F5F5F5] shadow-2xl shadow-black/40 transition-all duration-200"
          >
            <div className="mt-0.5">{icon}</div>
            <div className="flex-1 min-w-0 text-sm leading-snug">{t.text}</div>
            {t.undoAction && (
              <button
                onClick={() => {
                  t.undoAction?.();
                  onDismiss(t.id);
                }}
                className="inline-flex items-center gap-1 text-xs font-semibold text-[#E50914] hover:text-[#F40612] whitespace-nowrap shrink-0 cursor-pointer"
              >
                <Undo2 className="w-3.5 h-3.5" />
                Undo
              </button>
            )}
            <button
              onClick={() => onDismiss(t.id)}
              aria-label="Dismiss notification"
              className="text-neutral-400 hover:text-neutral-900 dark:hover:text-white shrink-0 cursor-pointer"
            >
              <X className="w-4 h-4" />
            </button>
          </div>
        );
      })}
    </div>
  );
}
