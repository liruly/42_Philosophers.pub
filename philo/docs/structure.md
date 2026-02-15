# プロジェクト構造

このドキュメントでは、Philosophersシミュレーションの主要な構造と、各モジュールで提供される公開関数について説明します。

## 1. データ構造の概要

シミュレーションは、主に以下の4つのデータ構造によって管理されています。これらの詳細は `data_structure.md` に記載されています。

*   **`e_msg_type` (列挙型)**: 哲学者の状態メッセージの種類を定義します。
*   **`t_config` (構造体)**: シミュレーションの初期設定値を保持します。
*   **`t_person` (構造体)**: 一人の哲学者に関する全ての情報を保持します。各哲学者のスレッドが自身の状態や共有リソースにアクセスするために使用します。
*   **`t_philo` (構造体)**: シミュレーション全体の管理情報を集約する中心的な構造体です。哲学者やフォークの配列、共有ミューテックスなどを保持します。

## 2. モジュールと公開関数

### `includes/philosophers.h`

プロジェクト全体の主要なヘッダーファイルであり、共通の定義と公開関数のプロトタイプが含まれています。

```c
// データ構造の定義 (e_msg_type, t_config, t_person, t_philo)
// ... (詳細は data_structure.md を参照)

// 1_init.c からの公開関数
int			process_input(int argc, char **argv, t_philo *philo);
int			init_philo(t_philo *philo);

// 2_threads.c からの公開関数
void		launch(t_philo *philo);

// 3_monitor.c からの公開関数
void		*supervisor_work(void *p);

// 4_actions.c からの公開関数
void		*person_work(void *p);

// 5_utils.c からの公開関数
void		terminate_philo(t_philo *philo);
void		state_message(int philo_id, t_msg_type msg_type, t_person *person);
long		get_ms(void);
int			ft_isdigit(int c);
int			ft_isspace(int c);
long		ft_atol(const char *str);
int			ft_atoi(const char *str);
bool		end_status(t_philo *philo, t_person *person);
```

### `srcs/0_main.c`

プログラムのエントリーポイントです。コマンドライン引数の処理、シミュレーションの初期化、スレッドの起動、および終了処理を行います。

```c
int main(int argc, char **argv);
```

### `srcs/1_init.c`

シミュレーションの初期設定とデータ構造の初期化を担当します。

*   **`process_input(int argc, char **argv, t_philo *philo)`**: コマンドライン引数を解析し、`t_philo`構造体に設定値を格納します。引数の検証も行います。
*   **`init_philo(t_philo *philo)`**: `t_philo`構造体内のミューテックス、哲学者（`t_person`）の配列などを初期化します。

### `srcs/2_threads.c`

哲学者スレッドと監視役スレッドの生成と管理を行います。

*   **`launch(t_philo *philo)`**: 全ての哲学者スレッドと監視役スレッドを生成し、シミュレーションを開始します。スレッドの終了を待ちます。

### `srcs/3_monitor.c`

シミュレーションの監視ロジックを実装します。哲学者の死亡や食事回数の監視を行います。

*   **`supervisor_work(void *p)`**: 監視役スレッドのメイン関数です。哲学者の状態を定期的にチェックし、シミュレーションの終了条件を判断します。

### `srcs/4_actions.c`

哲学者の行動（食事、睡眠、思考）に関するロジックを実装します。

*   **`person_work(void *p)`**: 各哲学者スレッドのメイン関数です。フォークの取得、食事、睡眠、思考のサイクルを管理します。

### `srcs/5_utils.c`

シミュレーション全体で利用されるユーティリティ関数を提供します。

*   **`terminate_philo(t_philo *philo)`**: シミュレーション終了時に、確保されたリソース（ミューテックス、メモリ）を解放します。
*   **`state_message(int philo_id, t_msg_type msg_type, t_person *person)`**: 哲学者の状態メッセージ（例: フォークを取った、食事中など）をタイムスタンプ付きで出力します。
*   **`getms(void)`**: 現在の時刻をミリ秒単位で取得します。
*   **`ft_isdigit(int c)`**: 文字が数字であるかを判定します。
*   **`ft_isspace(int c)`**: 文字が空白文字であるかを判定します。
*   **`ft_atol(const char *str)`**: 文字列をlong型に変換します。
*   **`ft_atoi(const char *str)`**: 文字列をint型に変換します。
*   **`end_status(t_philo *philo, t_person *person)`**: シミュレーションの終了状態を確認します。